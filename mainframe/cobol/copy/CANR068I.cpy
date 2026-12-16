      * ==================================================================
      * COPYBOOK : CANR068I - AMER1REINSURANCE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANR068I.
           05  CANR-REC-TYPE        PIC X(2).
           05  CANR-CANCELLATION-NO       PIC X(12).
           05  CANR-REINSURANCE-REF       PIC X(16).
           05  CANR-PRIORITY              PIC S9(9) COMP.
           05  CANR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANR-SETTLEMENT-DATE       PIC 9(8).
           05  CANR-SETTLEMENT-DATE-R REDEFINES CANR-SETTLEMENT-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-PORT-OF-LOADING       PIC X(5).
           05  CANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANR-QUANTITY              PIC S9(9) COMP.
           05  CANR-CREATED-TS            PIC X(26).
           05  CANR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANR-CURRENCY-CODE         PIC X(3).
           05  CANR-EXPIRY-DATE           PIC 9(8).
           05  CANR-EXPIRY-DATE-R REDEFINES CANR-EXPIRY-DATE.
               10  CANR-YYYY  PIC 9(4).
               10  CANR-MM    PIC 99.
               10  CANR-DD    PIC 99.
           05  CANR-FILLER          PIC X(34).
