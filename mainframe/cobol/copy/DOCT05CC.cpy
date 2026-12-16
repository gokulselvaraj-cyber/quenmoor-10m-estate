      * ==================================================================
      * COPYBOOK : DOCT05CC - EMEA1TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT05CC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(16).
           05  DOCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCT-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCT-PERIL-CODE            PIC X(4).
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-REMARKS               PIC X(120).
           05  DOCT-COUNTRY-CODE          PIC X(2).
           05  DOCT-LINE-COUNT            PIC S9(9) COMP.
           05  DOCT-APPROVED-FLAG         PIC X.
           05  DOCT-EXPIRY-DATE           PIC 9(8).
           05  DOCT-EXPIRY-DATE-R REDEFINES DOCT-EXPIRY-DATE.
               10  DOCT-YYYY  PIC 9(4).
               10  DOCT-MM    PIC 99.
               10  DOCT-DD    PIC 99.
           05  DOCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCT-CANCELLED-FLAG        PIC X.
           05  DOCT-FILLER          PIC X(28).
