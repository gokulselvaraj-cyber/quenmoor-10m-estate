      * ==================================================================
      * COPYBOOK : ADJS01SE - AMER STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS01SE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(10).
           05  ADJS-TREATY-REF            PIC X(12).
           05  ADJS-UPDATED-TS            PIC X(26).
           05  ADJS-SURVEYOR-REF          PIC X(12).
           05  ADJS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJS-REMARKS               PIC X(120).
           05  ADJS-QUANTITY              PIC S9(9) COMP.
           05  ADJS-PRIORITY              PIC S9(9) COMP.
           05  ADJS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJS-COUNTRY-CODE          PIC X(2).
           05  ADJS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJS-LIEN-FLAG             PIC X.
           05  ADJS-FILLER          PIC X(30).
