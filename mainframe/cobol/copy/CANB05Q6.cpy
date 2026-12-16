      * ==================================================================
      * COPYBOOK : CANB05Q6 - APAC1BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB05Q6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(10).
           05  CANB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANB-COUNTRY-CODE          PIC X(2).
           05  CANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANB-CANCELLED-FLAG        PIC X.
           05  CANB-PORT-OF-DISCHARGE     PIC X(5).
           05  CANB-EXPIRY-DATE           PIC 9(8).
           05  CANB-EXPIRY-DATE-R REDEFINES CANB-EXPIRY-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-CREATED-TS            PIC X(26).
           05  CANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-QUANTITY              PIC S9(9) COMP.
           05  CANB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-FILLER          PIC X(22).
