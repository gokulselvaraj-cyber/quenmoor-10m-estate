      * ==================================================================
      * COPYBOOK : RETT077W - NORDIC1TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT077W.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(16).
           05  RETT-BROKER-REF            PIC X(14).
           05  RETT-QUANTITY              PIC S9(9) COMP.
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-UPDATED-TS            PIC X(26).
           05  RETT-APPROVED-FLAG         PIC X.
           05  RETT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETT-EFFECTIVE-DATE        PIC 9(8).
           05  RETT-EFFECTIVE-DATE-R REDEFINES RETT-EFFECTIVE-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-FILLER          PIC X(36).
