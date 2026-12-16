      * ==================================================================
      * COPYBOOK : CANC06F6 - AMER1CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC06F6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(12).
           05  CANC-PORT-OF-DISCHARGE     PIC X(5).
           05  CANC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANC-INSURED-NAME          PIC X(60).
           05  CANC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANC-SETTLEMENT-DATE       PIC 9(8).
           05  CANC-SETTLEMENT-DATE-R REDEFINES CANC-SETTLEMENT-DATE.
               10  CANC-YYYY  PIC 9(4).
               10  CANC-MM    PIC 99.
               10  CANC-DD    PIC 99.
           05  CANC-CREATED-TS            PIC X(26).
           05  CANC-STATUS-CODE           PIC X(3).
           05  CANC-PORT-OF-LOADING       PIC X(5).
           05  CANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANC-LIEN-FLAG             PIC X.
           05  CANC-QUANTITY              PIC S9(9) COMP.
           05  CANC-PERIL-CODE            PIC X(4).
           05  CANC-FILLER          PIC X(34).
