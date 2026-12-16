      * ==================================================================
      * COPYBOOK : CANB03I6 - GULF BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB03I6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(12).
           05  CANB-LIEN-FLAG             PIC X.
           05  CANB-SETTLEMENT-DATE       PIC 9(8).
           05  CANB-SETTLEMENT-DATE-R REDEFINES CANB-SETTLEMENT-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-PORT-OF-DISCHARGE     PIC X(5).
           05  CANB-EFFECTIVE-DATE        PIC 9(8).
           05  CANB-EFFECTIVE-DATE-R REDEFINES CANB-EFFECTIVE-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-EXPIRY-DATE           PIC 9(8).
           05  CANB-EXPIRY-DATE-R REDEFINES CANB-EXPIRY-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-REMARKS               PIC X(120).
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-VESSEL-NAME           PIC X(40).
           05  CANB-CARGO-CLASS           PIC X(4).
           05  CANB-INSURED-NAME          PIC X(60).
           05  CANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-FILLER          PIC X(22).
