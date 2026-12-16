      * ==================================================================
      * COPYBOOK : DOCT070C - NORDIC1TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT070C.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(12).
           05  DOCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCT-CREATED-TS            PIC X(26).
           05  DOCT-EXPIRY-DATE           PIC 9(8).
           05  DOCT-EXPIRY-DATE-R REDEFINES DOCT-EXPIRY-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-SETTLEMENT-DATE       PIC 9(8).
           05  DOCT-SETTLEMENT-DATE-R REDEFINES DOCT-SETTLEMENT-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-EFFECTIVE-DATE        PIC 9(8).
           05  DOCT-EFFECTIVE-DATE-R REDEFINES DOCT-EFFECTIVE-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-PRIORITY              PIC S9(9) COMP.
           05  DOCT-STATUS-CODE           PIC X(3).
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-REMARKS               PIC X(120).
           05  DOCT-FILLER          PIC X(28).
