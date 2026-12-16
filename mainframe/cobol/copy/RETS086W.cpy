      * ==================================================================
      * COPYBOOK : RETS086W - GULF1STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS086W.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(16).
           05  RETS-TREATY-REF            PIC X(12).
           05  RETS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETS-PORT-OF-LOADING       PIC X(5).
           05  RETS-APPROVED-FLAG         PIC X.
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-BROKER-REF            PIC X(14).
           05  RETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETS-COUNTRY-CODE          PIC X(2).
           05  RETS-UPDATED-TS            PIC X(26).
           05  RETS-SURVEYOR-REF          PIC X(12).
           05  RETS-FILLER          PIC X(24).
