      * ==================================================================
      * COPYBOOK : CESO03K7 - GULF OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO03K7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(10).
           05  CESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESO-CANCELLED-FLAG        PIC X.
           05  CESO-EXPIRY-DATE           PIC 9(8).
           05  CESO-EXPIRY-DATE-R REDEFINES CESO-EXPIRY-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESO-PORT-OF-DISCHARGE     PIC X(5).
           05  CESO-PRIORITY              PIC S9(9) COMP.
           05  CESO-QUANTITY              PIC S9(9) COMP.
           05  CESO-PERIL-CODE            PIC X(4).
           05  CESO-FILLER          PIC X(23).
