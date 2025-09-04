/************************************************************************

 New generation FSH/QFS decompressor/compressor
 Version 1.22 - copyright (c) Denis Auroux 1998-2002
 auroux@math.polytechnique.fr
 http://www.math.polytechnique.fr/cmat/auroux/nfs/
 http://auroux.free.fr/nfs/

 This is free software. It is distributed under the terms of the 
 GNU General Public License.
 Distributing this software without its source code is illegal.

 CHANGES in v1.22:
 - added compatibility with multiscale bitmaps from FIFA

 CHANGES in v1.21:
 - added bitmap type 0x60 from NFS6 demo

 CHANGES in v1.2:
 - bug fix for insufficient memory allocation
 - added bitmap type 0x61 from NFS6 demo
 - added text attachment types 0x69 & 0x70 from NFS6 demo

 CHANGES in v1.11:
 - bug fix for global palettes

 CHANGES in v1.10 since v1.00:
 
 - extract 256-color bitmap alpha channels to ALPHA8.DAT text file
 - lost alpha-channel data in 256-color BMPs is read from ALPHA8.DAT
   or defaults to white.

 CHANGES since QFS Suite:
 
 - integrated everything into one single program
 - eliminated intermediary FSH step
 - Linux portability
 - QFS compression code is 20 times faster :-)
 - can be Windows-click-click-driven
 - added support for new NFS5 files
   (palette type 0x29, bitmap type 0x6D, compressed/multiscale bitmaps)
 - extracts alpha layer when present
 - SHPI.DAT has been replaced by human-readable INDEX.FSH
   (modify only with great care !)
 
 ************************************************************************/

#include "stdafx.h"
#include "Reader.h"
#include "sim015.h"
#include "common.h"

#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>

/* Windows compatibility */
#ifdef _WIN32
#include <direct.h>
#endif

typedef struct FSH_HDR {  /* header of a FSH file */
  char SHPI[4]; /* 'SHPI' */
  int filesize;
  int nbmp;
  char dirId[4];
} FSH_HDR;
    
typedef struct BMPDIR {
  char name[4];
  int ofs;
} BMPDIR;

typedef struct BMPHEAD {
  int size,null,ofsbmp;
  int hsz,wid,hei;
  short planes,bpp;
  int compr,imsz,xpel,ypel,clrs,clri;
} BMPHEAD;

typedef struct ENTRYHDR {
  int code;
  short width,height;
  short misc[4];
} ENTRYHDR;

int inlen;
unsigned char *inbuf;



void quotify(unsigned char *src,int len,char *dest)
{
  while (len--) {
    if ((*src>32)&&(*src<=126)&&(*src!='%'))
      *(dest++)=*(src++);
    else {
      *(dest++)='%';
      *(dest++)="0123456789ABCDEF"[(*src)>>4];
      *(dest++)="0123456789ABCDEF"[(*src)&15];
      src++;
    }
  }
  *dest=0;
}

void hexify(unsigned char *src,int len,char *dest)
{
  while (len--) {
      *(dest++)="0123456789ABCDEF"[(*src)>>4];
      *(dest++)="0123456789ABCDEF"[(*src)&15];
      src++;
  }
  *dest=0;
}


/* convert a color palette from NFS format to BMP format */
void makepal(unsigned char *pos,int *len,int *pal)
{
  int i,code;
  struct ENTRYHDR *hdr;
  unsigned char *ptr;
  unsigned short *p16;
  
  memset(pal,0,1024);
  ptr=pos+16;
  hdr=(struct ENTRYHDR *)pos;
  code=hdr->code&0xff;
  *len=hdr->width;

  if (code==0x24) {
    for (i=0;i<*len;i++,ptr+=3)
      pal[i]=65536*ptr[0]+256*ptr[1]+ptr[2];
  } else if (code==0x22) {
    for (i=0;i<*len;i++,ptr+=3)
      pal[i]=(65536*ptr[0]+256*ptr[1]+ptr[2])<<2;
  } else if (code==0x2D) {
    p16=(unsigned short *)ptr;
    for (i=0;i<*len;i++,p16++) {
      pal[i]=((*p16&0x1F)+256*((*p16>>5)&0x1F)+65536*((*p16>>10)&0x1F))<<3;
      if (*p16&0x8000) pal[i]+=0xFF000000;
    }
  } else if (code==0x29) {
    p16=(unsigned short *)ptr;
    for (i=0;i<*len;i++,p16++) {
      pal[i]=((*p16&0x1f)+128*((*p16>>5)&0x3F)+65536*((*p16>>11)&0x1F))<<3;
    }
  } else if (code==0x2A) {
    memcpy(pal,ptr,4*(*len));
  }
  else { TRACE("Unknown palette format.\n"); return; }
}    


/* unpack a DXT packed color */

void unpack_dxt(unsigned char mask, unsigned short col1, unsigned short col2,
                unsigned char *target)
{
  unsigned short r1,g1,b1,r2,g2,b2;
  r1=8*(col1&31);  g1=4*((col1>>5)&63);  b1=8*(col1>>11);
  r2=8*(col2&31);  g2=4*((col2>>5)&63);  b2=8*(col2>>11);
  
  switch (mask) {
    case 0: target[0]=(unsigned char)r1; target[1]=(unsigned char)g1; target[2]=(unsigned char)b1; break;
    case 1: target[0]=(unsigned char)r2; target[1]=(unsigned char)g2; target[2]=(unsigned char)b2; break;
    case 2: 
      if (col1>col2) {
        target[0]=(2*r1+r2)/3; target[1]=(2*g1+g2)/3; target[2]=(2*b1+b2)/3;
      } else {
        target[0]=(r1+r2)/2; target[1]=(g1+g2)/2; target[2]=(b1+b2)/2;
      } break;
    case 3: 
      if (col1>col2) {
        target[0]=(r1+2*r2)/3; target[1]=(g1+2*g2)/3; target[2]=(b1+2*b2)/3;
      } else {
        target[0]=target[1]=target[2]=0;
      } break;
  }
}



/* FSH expansion to BMPs */

void fsh_to_bmp(CListFsh& Output)
{   
  CMemFile *pOutput,*pAlpha;
  unsigned short *sbuf;
  int nbmp,i,j,k,l,m,hasglobpal,globpallen,offs,nxoffs,paloffs,auxoffs,nattach;
  int isbmp,locpallen,bmpw,curoffs,compressed;
  int numscales, packed_mbp, mbp_len, mbpp_len;
  int globpal[256],locpal[256];
  struct FSH_HDR *fshhdr;
  struct BMPDIR *dir;
  struct ENTRYHDR *hdr,*auxhdr,*palhdr;
  struct BMPHEAD bmphdr;
  unsigned char pad[32768],*ptr,*bmpptr;
  
  fshhdr= (struct FSH_HDR *)inbuf;
  dir   = (struct BMPDIR *)(inbuf+16);      
  nbmp  = fshhdr->nbmp;
  sprintf((char*)pad,"SHPI %d objects, tag ",nbmp);
  quotify((unsigned char*)fshhdr->dirId,4,(char*)pad+strlen((char*)pad));
  puts((char*)pad);
  TRACE("%s\n",pad);  
  
  if (inlen<200000) i=4*inlen;
  else if (inlen<500000) i=2*inlen;
  else i=inlen+500000;
  TRACE("BUFSZ %d\n",i); /* buffer alloc size for file recomposition */
  
  /* look for a global palette */
  j=-1; hasglobpal=0;
  for (i=0;i<nbmp;i++) if (!hasglobpal) 
  {
    hdr=(struct ENTRYHDR *)(inbuf+dir[i].ofs);
    k=hdr->code&0xff;
    if ((k==0x22)||(k==0x24)||(k==0x2D)||(k==0x2A)||(k==0x29)) j=i;
    if (!strncmp(dir[i].name,"!pal",4)) hasglobpal=1;
  }
  hasglobpal=j;
  if (hasglobpal>=0)
  {
   makepal(inbuf+dir[hasglobpal].ofs,&globpallen,globpal);
   TRACE("GLOBPAL %04d.BIN\n",hasglobpal);
   TRACE("Found a global palette (tag '%c%c%c%c', will be saved as '%04d.BIN') with %d colors.\n",
     dir[hasglobpal].name[0],dir[hasglobpal].name[1],
     dir[hasglobpal].name[2],dir[hasglobpal].name[3],hasglobpal,globpallen);
  }
  else
  {
    TRACE("NOGLOBPAL\n");
    TRACE("No global palette.\n");
  }

  j=fshhdr->filesize;
  for (i=0;i<nbmp;i++) 
    if (dir[i].ofs<j) j=dir[i].ofs;

  if (j>16+8*nbmp) 
  {
    TRACE("!PAD %d ",j-16-8*nbmp);
    hexify(inbuf+16+8*nbmp,j-16-8*nbmp,(char*)pad);
    TRACE("%s\n",pad);
  }
  
  /* main loop */
  for (i=0;i<nbmp;i++) {
    offs=dir[i].ofs;
    /* offset of the following entry ? */
    nxoffs=fshhdr->filesize;
    for (j=0;j<nbmp;j++) 
      if ((dir[j].ofs<nxoffs)&&(dir[j].ofs>offs)) nxoffs=dir[j].ofs;
    if (((i==nbmp-1)&&(nxoffs!=fshhdr->filesize)) ||
        ((i<nbmp-1)&&(nxoffs!=dir[i+1].ofs))) {
        TRACE("WARNING: FSH bitmaps are not correctly ordered.\n"
              "The reverse conversion from .BMP to .FSH/.QFS may give a corrupted file.\n");  
    }

    _fsh_bmp Data,*pData;       
    Output.AddTail(Data);
    pData   = &Output.GetTail();
    pOutput = &pData->Bmp;
    pAlpha  = &pData->Alpha;
    
    /* understand the attachment structure */
    hdr=(struct ENTRYHDR *)(inbuf+offs);
    j=hdr->code&0x7f;
    isbmp = (j==0x78)||(j==0x7B)||(j==0x7D)||(j==0x7E)||(j==0x7F)||(j==0x6D)
            ||(j==0x61)||(j==0x60);
    compressed = (hdr->code&0x80);

    if (isbmp) {
      auxhdr=hdr; auxoffs=offs; nattach=0; palhdr=NULL; paloffs=0;
      while (auxhdr->code>>8) {
       nattach++;
       auxoffs+=(auxhdr->code>>8);
       if (auxoffs>nxoffs) {
          TRACE("ERROR: incorrect attachment structure !\n"); return;
       }
       if (auxoffs==nxoffs) break;
       auxhdr=(struct ENTRYHDR *)(inbuf+auxoffs);
       j=auxhdr->code&255;
       if ((hdr->code&0x7f)==0x7B)
         if ((j==0x22)||(j==0x24)||(j==0x2D)||(j==0x2A)||(j==0x29))
           { palhdr=auxhdr; paloffs=auxoffs; }
      }
      
      numscales=0;
      if (!compressed) { /* look for multiscale NFS5 bitmaps ? */
        if ((hdr->misc[3]&0x0fff)==0) numscales=(hdr->misc[3]>>12)&0x0f;
        if ((hdr->width%(1<<numscales))||(hdr->height%(1<<numscales)))
          numscales=0;
        if (numscales) {
          j=hdr->code&0x7f;
          if (j==0x7B || j==0x61) k=2; /* in half-bytes per pixel ! */
          else if (j==0x7D) k=8;
          else if (j==0x7F) k=6;
          else if (j==0x60) k=1;
          else k=4;
          mbp_len=mbpp_len=0;
          for (l=0;l<=numscales;l++) {
            bmpw=(hdr->width>>l);
            if ((hdr->code&0x7E) == 0x60) bmpw+=(4-bmpw)&3; /* 4x4 DXT blocks */
            m=(hdr->height>>l);
            if ((hdr->code&0x7E) == 0x60) m+=(4-m)&3;
            mbp_len+=(bmpw*m)*k/2;
            mbpp_len+=(bmpw*m)*k/2;
            if ((hdr->code&0x7E) != 0x60) {
              mbp_len+=((16-mbp_len)&15); /* padding */
              if (l==numscales) mbpp_len+=((16-mbpp_len)&15);
            }
          }
          packed_mbp = 0;
          if (((hdr->code>>8) != mbp_len+16) && ((hdr->code>>8) != 0) ||
              ((hdr->code>>8) == 0) && (mbp_len+offs+16!=nxoffs))
          {
            packed_mbp = 1;
            if (((hdr->code>>8) != mbpp_len+16) && ((hdr->code>>8) != 0) ||
                ((hdr->code>>8) == 0) && (mbpp_len+offs+16!=nxoffs))
               numscales=0;
          }
        }
      }
    }
    
    /* name things */
    quotify((unsigned char*)dir[i].name,4,(char*)pad);
    printf("'%s' [%02X] -> ",pad,hdr->code&0xff);
    TRACE("%s ",pad);
    
    if (isbmp) {
      l=numscales;
      curoffs=offs+16;
      bmpptr=inbuf;
      j=nxoffs-curoffs;
      if (compressed) {
        bmpptr=uncompress_data(inbuf+curoffs,&j,NULL,NULL);
        curoffs=0;
      }

      if (!numscales) {
        sprintf((char*)pad,"%04d.BMP",i);
        printf("'%s' (%dx%d) ",pad,hdr->width,hdr->height);
        if (compressed) printf("(compressed) ");
         TRACE("%s\n",pad);
         TRACE("BMP %02X +%d %d %d {%d %d %d %d}\n",
            hdr->code&0xff,nattach,hdr->width,hdr->height,
            hdr->misc[0],hdr->misc[1],hdr->misc[2],hdr->misc[3]);
      } else {
         printf("multiscale '%04d-[0 to %d].BMP' (up to %dx%d) ",
           i,numscales,hdr->width,hdr->height);
         TRACE("%04d-%%d.BMP\n",i);
        if (nattach)
          TRACE("MB%c+%d %02X x%d %d %d {%d %d %d}\n", 
            packed_mbp?'Q':'P', nattach,
            hdr->code&0xff,numscales,hdr->width,hdr->height,
            hdr->misc[0],hdr->misc[1],hdr->misc[2]);
        else
          TRACE("MB%c %02X x%d %d %d {%d %d %d}\n",
            packed_mbp?'Q':'P',
            hdr->code&0xff,numscales,hdr->width,hdr->height,
            hdr->misc[0],hdr->misc[1],hdr->misc[2]);
      }
     
     while (l>=0) {
      if (numscales) sprintf((char*)pad,"%04d-%d.BMP",i,l);
      else sprintf((char*)pad,"%04d.BMP",i);
      //bmp=fopen(pad,"wb");

      //if (bmp==NULL) { printf("Unable to create file.\n"); abort(); }
      
      /* prepare a BMP header */
	    pOutput->Write("B",1);
	    pOutput->Write("M",1);
      //fputc('B',bmp);
      //fputc('M',bmp);
      memset(&bmphdr,0,sizeof(bmphdr));
      bmphdr.hsz=40;
      bmphdr.planes=1;
      bmphdr.wid=hdr->width;
      bmphdr.hei=hdr->height;

      /* and also for the alpha channel if needed */
      if (((hdr->code&0x7f)==0x7D)||((hdr->code&0x7f)==0x7E)||
          ((hdr->code&0x7f)==0x6D)||((hdr->code&0x7f)==0x61)) {
        if (numscales) 
			sprintf((char*)pad,"%04d-%da.BMP",i,l);
        else 
			sprintf((char*)pad,"%04d-a.BMP",i);
        //if (l==numscales) { /* only the first time */ 
        //  if (numscales) fprintf(log,"alpha %04d-%%da.BMP\n",i);
        //  else fprintf(log,"alpha %s\n",pad);
        //  printf(" (alpha: %s) ",pad);
        //}
        
        
        //alpha=fopen(pad,"wb");
        //if (alpha==NULL) { printf("Unable to create file.\n"); abort(); }
        if (pAlpha) pAlpha->Write("B",1);
        if (pAlpha) pAlpha->Write("M",1);
        //fputc('B',alpha);
        //fputc('M',alpha);
        /* alpha channel is always 8-bit */
        bmpw=hdr->width;        
        bmphdr.size=54+4*256+bmpw*hdr->height;
        bmphdr.ofsbmp=54+4*256;
        bmphdr.bpp=8;
        bmphdr.imsz=bmpw*hdr->height;
        if (pAlpha) pAlpha->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,alpha);
      }
      
      if ((hdr->code&0x7f)==0x7B) { /* 8-bit bitmap */
        if (l==numscales) TRACE("8 bit ");
        if (palhdr!=NULL) {
          makepal(inbuf+paloffs,&locpallen,locpal);
          if (l==numscales) TRACE("(local palette)\n");
          /* save some alpha channel data */
          //if (numscales) sprintf((char*)pad,"%04d-%d.BMP",i,l);
          //else sprintf((char*)pad,"%04d.BMP",i);
		  //makealpha8(&alpha8,pad,locpal);
          //if (!makealpha8(&alpha8,pad,locpal))
            //if (l==numscales) 
			//	printf("Couldn't write alpha channel data !\n");
        } 
        else if (hasglobpal>=0) {
          memcpy(locpal,globpal,1024);
          locpallen=globpallen;
          if (l==numscales) TRACE("(global palette)\n");
        }
        else {
          memset(locpal,0,1024);
          if (l==numscales) TRACE("(NO PALETTE !)\n");
          locpallen=0;
        }
        
        bmpw=hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+4*256+bmpw*hdr->height;
        bmphdr.ofsbmp=54+4*256;
        bmphdr.bpp=8;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
		    pOutput->Write(locpal,1024);
        //fwrite(locpal,1,1024,bmp);
        for (k=hdr->height-1;k>=0;k--) 
			  pOutput->Write(bmpptr+curoffs+k*hdr->width,bmpw);
        //fwrite(bmpptr+curoffs+k*hdr->width,1,bmpw,bmp);
        curoffs+=hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x7D) { /* 32-bit bitmap */
        if (l==numscales) TRACE("32 bit (8:8:8:8)\n");
        
        for (k=0;k<256;k++) locpal[k]=k*0x01010101;
        if (pAlpha) pAlpha->Write(locpal,1024);
        //fwrite(locpal,1,1024,alpha);
        for (k=hdr->height-1;k>=0;k--) {
          ptr=bmpptr+curoffs+4*k*hdr->width;
          for (j=0;j<hdr->width;j++) pad[j]=ptr[4*j+3];
           //fwrite(pad,1,bmpw,alpha);          
          if (pAlpha) pAlpha->Write(pad,bmpw);
        }
        //fclose(alpha);
        
        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height-1;k>=0;k--) {
          ptr=bmpptr+curoffs+4*k*hdr->width;
          for (j=0;j<hdr->width;j++) 
           { pad[3*j]=ptr[4*j]; pad[3*j+1]=ptr[4*j+1]; pad[3*j+2]=ptr[4*j+2]; }
          //fwrite(pad,1,bmpw,bmp);
		      pOutput->Write(pad,bmpw);		 
        }
        curoffs+=4*hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x7F) { /* 24-bit bitmap */
        if (l==numscales) TRACE("24 bit (0:8:8:8)\n");
        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;	
        pOutput->SetLength(bmphdr.size);
    		pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height-1;k>=0;k--) {
		       pOutput->Write(bmpptr+curoffs+3*k*hdr->width,bmpw);
          //fwrite(bmpptr+curoffs+3*k*hdr->width,1,bmpw,bmp);
        }
        curoffs+=3*hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x7E) { /* 15-bit bitmap */
        if (l==numscales) TRACE("16 bit (1:5:5:5)\n");

        for (k=0;k<256;k++) locpal[k]=0;
        locpal[0]=0xffffffff;
        if (pAlpha) pAlpha->Write(locpal,1024);
//        fwrite(locpal,1,1024,alpha);
        for (k=hdr->height-1;k>=0;k--) {
          sbuf=(unsigned short *)(bmpptr+curoffs+2*k*hdr->width);
          for (j=0;j<hdr->width;j++) pad[j]=((sbuf[j]&0x8000)?0:1);
         // fwrite(pad,1,bmpw,alpha);
          if (pAlpha) pAlpha->Write(pad,bmpw);
        }
        //fclose(alpha);
        
        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height-1;k>=0;k--) {
          sbuf=(unsigned short *)(bmpptr+curoffs+2*k*hdr->width);
          for (j=0;j<hdr->width;j++) {
           pad[3*j]=(sbuf[j]&0x1f)<<3;
           pad[3*j+1]=((sbuf[j]>>5)&0x1f)<<3;
           pad[3*j+2]=((sbuf[j]>>10)&0x1f)<<3;
          }
          //fwrite(pad,1,bmpw,bmp);
		      pOutput->Write(pad,bmpw);
        }
        curoffs+=2*hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x78) { /* 15-bit bitmap */
        if (l==numscales) TRACE("16 bit (0:5:6:5)\n");
        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height-1;k>=0;k--) {
          sbuf=(unsigned short *)(bmpptr+curoffs+2*k*hdr->width);
          for (j=0;j<hdr->width;j++) {
           pad[3*j]=(sbuf[j]&0x1f)<<3;
           pad[3*j+1]=((sbuf[j]>>5)&0x3f)<<2;
           pad[3*j+2]=((sbuf[j]>>11)&0x1f)<<3;
          }
          //fwrite(pad,1,bmpw,bmp);
		      pOutput->Write(pad,bmpw);
        }
        curoffs+=2*hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x6D) { /* 4x4=16-bit bitmap */
        if (l==numscales) TRACE("16 bit (4:4:4:4)\n");

        for (k=0;k<16;k++) locpal[k]=k*0x11111111;
        for (k=16;k<256;k++) locpal[k]=0;
        if (pAlpha) pAlpha->Write(locpal,1024);
//        fwrite(locpal,1,1024,alpha);
        for (k=hdr->height-1;k>=0;k--) {
          ptr=bmpptr+curoffs+2*k*hdr->width;
          for (j=0;j<hdr->width;j++) pad[j]=ptr[2*j+1]>>4;
          if (pAlpha) pAlpha->Write(pad,bmpw);
          //fwrite(pad,1,bmpw,alpha);
        }
        //fclose(alpha);
        
        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height-1;k>=0;k--) {
          ptr=bmpptr+curoffs+2*k*hdr->width;
          for (j=0;j<hdr->width;j++) {
            pad[3*j]=0x11*(ptr[2*j]&15); 
            pad[3*j+1]=0x11*(ptr[2*j]>>4); 
            pad[3*j+2]=0x11*(ptr[2*j+1]&15);
          }
          //fwrite(pad,1,bmpw,bmp);
		      pOutput->Write(pad,bmpw);
        }
        curoffs+=2*hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x61) { /* NFS6 DXT3 packed bitmap */
        if (l==numscales) TRACE("DXT3 packed\n");
        for (k=0;k<16;k++) locpal[k]=k*0x11111111;
        for (k=16;k<256;k++) locpal[k]=0;
        //fwrite(locpal,1,1024,alpha);
        if (pAlpha) pAlpha->Write(locpal,1024);
        for (k=hdr->height/4-1;k>=0;k--) {
          ptr=bmpptr+curoffs+4*k*hdr->width;
         for (m=6;m>=0;m-=2) {
          for (j=0;j<hdr->width/4;j++) {
            pad[4*j]=(ptr[16*j+m]&15);
            pad[4*j+1]=(ptr[16*j+m]>>4);
            pad[4*j+2]=(ptr[16*j+m+1]&15);
            pad[4*j+3]=(ptr[16*j+m+1]>>4);
          }
          if (pAlpha) pAlpha->Write(pad,hdr->width);
          //fwrite(pad,1,hdr->width,alpha);
         }
        }
        //fclose(alpha);

        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height/4-1;k>=0;k--) {
          ptr=bmpptr+curoffs+4*k*hdr->width;
          sbuf=(unsigned short *)ptr;
         for (m=15;m>=12;m--) {
          for (j=0;j<hdr->width/4;j++) {
            unpack_dxt(ptr[16*j+m]&3, sbuf[8*j+4], sbuf[8*j+5], pad+12*j);
            unpack_dxt((ptr[16*j+m]>>2)&3, sbuf[8*j+4], sbuf[8*j+5], pad+12*j+3);
            unpack_dxt((ptr[16*j+m]>>4)&3, sbuf[8*j+4], sbuf[8*j+5], pad+12*j+6);
            unpack_dxt((ptr[16*j+m]>>6)&3, sbuf[8*j+4], sbuf[8*j+5], pad+12*j+9);
          }
          //fwrite(pad,1,bmpw,bmp);
		        pOutput->Write(pad,bmpw);
         }
        }
        curoffs+=hdr->width*hdr->height;
      }
      else
      if ((hdr->code&0x7f)==0x60) { /* NFS6 DXT1 packed bitmap */
        if (l==numscales) TRACE("DXT1 packed\n");
        bmpw=3*hdr->width;
        while (bmpw&3) bmpw++;
        bmphdr.size=54+bmpw*hdr->height;
        bmphdr.ofsbmp=54;
        bmphdr.bpp=24;
        bmphdr.imsz=bmpw*hdr->height;
        pOutput->SetLength(bmphdr.size);
		    pOutput->Write(&bmphdr,sizeof(bmphdr));
        //fwrite(&bmphdr,sizeof(bmphdr),1,bmp);
        for (k=hdr->height/4-1;k>=0;k--) {
          ptr=bmpptr+curoffs+2*k*hdr->width;
          sbuf=(unsigned short *)ptr;
         for (m=7;m>=4;m--) {
          for (j=0;j<hdr->width/4;j++) {
            unpack_dxt(ptr[8*j+m]&3, sbuf[4*j], sbuf[4*j+1], pad+12*j);
            unpack_dxt((ptr[8*j+m]>>2)&3, sbuf[4*j], sbuf[4*j+1], pad+12*j+3);
            unpack_dxt((ptr[8*j+m]>>4)&3, sbuf[4*j], sbuf[4*j+1], pad+12*j+6);
            unpack_dxt((ptr[8*j+m]>>6)&3, sbuf[4*j], sbuf[4*j+1], pad+12*j+9);
          }
          //fwrite(pad,1,bmpw,bmp);
		        pOutput->Write(pad,bmpw);
         }
        }
        curoffs+=hdr->width*hdr->height/2;
      }
      //fclose(bmp);
      
      if (numscales) { /* multiscale loop */
        hdr->width/=2;
        hdr->height/=2;
        if ((hdr->code&0x7E)==0x60) {
          hdr->width+=(4-hdr->width)&3;  /* 4x4 blocks */
          hdr->height+=(4-hdr->height)&3;
        } else {
          j=(curoffs-offs)&15;
          if (j && (!packed_mbp)) curoffs+=16-j; /* padding */
        }
      }
      l--;
    }
    
    if (compressed) {
        free(bmpptr);
        if (hdr->code>>8) curoffs=offs+(hdr->code>>8);
        else curoffs=nxoffs;
      }
      
      /* now, look at the attachments if any */
      auxhdr=hdr; auxoffs=offs;
      //if (nattach>0) printf("  (attached:");
      k=nattach;
      while (k>0) {
        k--;
        auxoffs+=(auxhdr->code>>8);
        if (curoffs<auxoffs) {
          TRACE("!PAD %d ",auxoffs-curoffs);
          hexify(inbuf+curoffs,auxoffs-curoffs,(char*)pad);
          //TRACE("%s\n",pad);
        }
        auxhdr=(struct ENTRYHDR *)(inbuf+auxoffs);
        j=auxhdr->code&0xff;
        if (((hdr->code&0x7f)==0x7b)&&(auxhdr==palhdr)) {
          TRACE(" palette");
          TRACE("PAL %02X %d %d {%d %d %d %d}\n",
             auxhdr->code&0xff,auxhdr->width,auxhdr->height,
             auxhdr->misc[0],auxhdr->misc[1],auxhdr->misc[2],auxhdr->misc[3]);
          if ((j==0x2D)||(j==0x29)) j=2;
          else if (j==0x2A) j=4;
          else j=3;
          curoffs=auxoffs+16+auxhdr->width*j;
        }
        else if ((auxhdr->code&0xff)==0x6F) {
          TRACE(" text");
          TRACE("TXT %02X %d %d\n",
             auxhdr->code&0xff,auxhdr->width,auxhdr->height);
          quotify(inbuf+auxoffs+8,auxhdr->width,(char*)pad);
          TRACE("%s\n",pad);
          curoffs=auxoffs+8+auxhdr->width;
        }
        else if ((auxhdr->code&0xff)==0x69) {
          TRACE(" text");
          TRACE("ETXT %02X %d %d {%d %d %d %d}\n",
             auxhdr->code&0xff,auxhdr->width,auxhdr->height,
             auxhdr->misc[0],auxhdr->misc[1],auxhdr->misc[2],auxhdr->misc[3]);
          quotify(inbuf+auxoffs+16,auxhdr->width,(char*)pad);
          TRACE("%s\n",pad);
          curoffs=auxoffs+16+auxhdr->width;
        }
        else if ((auxhdr->code&0xff)==0x70) {
          TRACE(" text");
          TRACE("ETXT %02X ",
             auxhdr->code&0xff);
          quotify(inbuf+auxoffs+4,12,(char*)pad);
          TRACE("%s\n",pad);
          curoffs=auxoffs+16;
        }
        else {
          printf(" data");
          UINT uJ;
          /*j=auxhdr->code>>8;
          if (j==0) j=nxoffs-auxoffs;
          if (j>16384) { TRACE("Attached data too large !\n"); return; }
          TRACE("BIN %02X %d\n",auxhdr->code&0xff,j);
          hexify(inbuf+auxoffs,j,(char*)pad);
          TRACE("%s\n",pad);
          curoffs=auxoffs+j;*/
          uJ=auxhdr->code>>8;
          if (uJ==0) j=nxoffs-auxoffs;
          if (uJ>16384) { TRACE("Attached data too large !\n"); return; }
          TRACE("BIN %02X %d\n",auxhdr->code&0xff,j);
          hexify(inbuf+auxoffs,uJ,(char*)pad);
          TRACE("%s\n",pad);
          curoffs=auxoffs+uJ;
        }
      }
      if (nattach>0) printf(")\n");
      
      if (curoffs<nxoffs) {
        TRACE("!PAD %d ",nxoffs-curoffs);
        hexify(inbuf+curoffs,nxoffs-curoffs,(char*)pad);
        TRACE("%s\n",pad);
      }
      if (curoffs>nxoffs) {
          TRACE("WARNING: passed the next block ?\n");
      //  printf("Press Enter to continue.\n");
      //  getchar();
      }
    }
    else {
      /* not a bitmap */
      //j=hdr->code&0xff;
      //sprintf((char*)pad,"%04d.BIN",i);
      //printf("'%s'",pad);
      //if (j==0x24) printf(" (24-bit palette)");
      //if (j==0x22) printf(" (24-bit DOS palette)");
      //if (j==0x2D) printf(" (16-bit palette)");
      //if (j==0x29) printf(" (16-bit NFS5 palette)");
      //if (j==0x2A) printf(" (32-bit palette)");
      //printf("\n");
      //fprintf(log,"%s\nBIN\n",pad);

      //bmp=fopen(pad,"wb");
      //if (bmp==NULL) { printf("Unable to create file.\n"); abort(); }
	  pOutput->Write(inbuf+offs,nxoffs-offs);
      //fwrite(inbuf+offs,1,nxoffs-offs,bmp); /* v1.11 bugfix */
      //fclose(bmp);
    }
  }

  //fprintf(log,"#END\n");
  //fclose(log);
 // if (alpha8!=NULL) fclose(alpha8);
}


int FSHtoBMP(unsigned char* pData, int filesize, CMemRFile* pOutput, CMemRFile* pAlpha)
{   
  if (filesize<4) return -2;

  inbuf=(unsigned char*)malloc(filesize+2048); /* safety margin */

  if (inbuf==NULL)  return -1;
  memcpy(inbuf,pData,filesize);  
  CListFsh Output;
  
  if (!strncmp((const char*)inbuf,"SHPI",4)) {  
    /* this is a FSH file */          
    fsh_to_bmp(Output);
  }
  else 
  {
    free(inbuf);
    return -3;
  }

  if (Output.GetHeadPosition())
  {
    int    iLength;
    BYTE * pData;
    if (pOutput)  
    {
      iLength = Output.GetHead().Bmp.GetLength();
      pData = Output.GetHead().Bmp.Detach();
      pOutput->Attach(pData,iLength);
    }
    if (pAlpha)  
    {
      iLength = Output.GetHead().Alpha.GetLength();
      if (iLength)
      {
        pData = Output.GetHead().Alpha.Detach();
        pAlpha->Attach(pData,iLength);
      }
    }
  }

  free(inbuf);
  return 1;
}


int FSHtoBMP(unsigned char* pData, int filesize, CListFsh& Output)
{   
  if (filesize<4) return -2;

  inbuf=(unsigned char*)malloc(filesize+2048); /* safety margin */

  if (inbuf==NULL)  return -1;
  memcpy(inbuf,pData,filesize);  
  
  if (!strncmp((const char*)inbuf,"SHPI",4)) {  
    /* this is a FSH file */          
    fsh_to_bmp(Output);
  }
  else 
  {
    free(inbuf);
    return -3;
  }

  free(inbuf);
  return 1;
}

