      * ==================================================================
      * COPYBOOK : BINC086S - GULF1CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC086S.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(16).
           05  BINC-TREATY-REF            PIC X(12).
           05  BINC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINC-CURRENCY-CODE         PIC X(3).
           05  BINC-UPDATED-TS            PIC X(26).
           05  BINC-CANCELLED-FLAG        PIC X.
           05  BINC-REMARKS               PIC X(120).
           05  BINC-STATUS-CODE           PIC X(3).
           05  BINC-SETTLEMENT-DATE       PIC 9(8).
           05  BINC-SETTLEMENT-DATE-R REDEFINES BINC-SETTLEMENT-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-BROKER-REF            PIC X(14).
           05  BINC-PERIL-CODE            PIC X(4).
           05  BINC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINC-QUANTITY              PIC S9(9) COMP.
           05  BINC-FILLER          PIC X(20).
