      * ==================================================================
      * COPYBOOK : BINL02WS - IBERIA LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL02WS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(12).
           05  BINL-LIEN-FLAG             PIC X.
           05  BINL-QUANTITY              PIC S9(9) COMP.
           05  BINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINL-CURRENCY-CODE         PIC X(3).
           05  BINL-UPDATED-TS            PIC X(26).
           05  BINL-CARGO-CLASS           PIC X(4).
           05  BINL-EXPIRY-DATE           PIC 9(8).
           05  BINL-EXPIRY-DATE-R REDEFINES BINL-EXPIRY-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-BROKER-REF            PIC X(14).
           05  BINL-SETTLEMENT-DATE       PIC 9(8).
           05  BINL-SETTLEMENT-DATE-R REDEFINES BINL-SETTLEMENT-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINL-PORT-OF-DISCHARGE     PIC X(5).
           05  BINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINL-FILLER          PIC X(20).
