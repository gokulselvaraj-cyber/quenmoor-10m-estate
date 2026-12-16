      * ==================================================================
      * COPYBOOK : LINI07OI - IBERIA1INLAND LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINI07OI.
           05  LINI-REC-TYPE        PIC X(2).
           05  LINI-LINESLIP-NO           PIC X(12).
           05  LINI-INLAND-REF            PIC X(12).
           05  LINI-QUANTITY              PIC S9(9) COMP.
           05  LINI-APPROVED-FLAG         PIC X.
           05  LINI-CANCELLED-FLAG        PIC X.
           05  LINI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINI-CREATED-BY            PIC X(12).
           05  LINI-PERIL-CODE            PIC X(4).
           05  LINI-CURRENCY-CODE         PIC X(3).
           05  LINI-UPDATED-TS            PIC X(26).
           05  LINI-PORT-OF-DISCHARGE     PIC X(5).
           05  LINI-REMARKS               PIC X(120).
           05  LINI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINI-EXPIRY-DATE           PIC 9(8).
           05  LINI-EXPIRY-DATE-R REDEFINES LINI-EXPIRY-DATE.
               10  LINI-YYYY  PIC 9(4).
               10  LINI-MM    PIC 99.
               10  LINI-DD    PIC 99.
           05  LINI-FILLER          PIC X(34).
