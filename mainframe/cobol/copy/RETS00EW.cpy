      * ==================================================================
      * COPYBOOK : RETS00EW - STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS00EW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(10).
           05  RETS-VESSEL-NAME           PIC X(40).
           05  RETS-BROKER-REF            PIC X(14).
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-UPDATED-TS            PIC X(26).
           05  RETS-CREATED-BY            PIC X(12).
           05  RETS-LIEN-FLAG             PIC X.
           05  RETS-CARGO-CLASS           PIC X(4).
           05  RETS-CREATED-TS            PIC X(26).
           05  RETS-TREATY-REF            PIC X(12).
           05  RETS-FILLER          PIC X(24).
