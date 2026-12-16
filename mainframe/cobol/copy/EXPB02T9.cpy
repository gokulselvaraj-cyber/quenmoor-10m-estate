      * ==================================================================
      * COPYBOOK : EXPB02T9 - IBERIA BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB02T9.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(10).
           05  EXPB-EFFECTIVE-DATE        PIC 9(8).
           05  EXPB-EFFECTIVE-DATE-R REDEFINES EXPB-EFFECTIVE-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-APPROVED-FLAG         PIC X.
           05  EXPB-LIEN-FLAG             PIC X.
           05  EXPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPB-QUANTITY              PIC S9(9) COMP.
           05  EXPB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPB-EXPIRY-DATE           PIC 9(8).
           05  EXPB-EXPIRY-DATE-R REDEFINES EXPB-EXPIRY-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-CREATED-TS            PIC X(26).
           05  EXPB-FILLER          PIC X(37).
