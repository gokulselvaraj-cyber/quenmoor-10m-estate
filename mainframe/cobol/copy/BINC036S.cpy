      * ==================================================================
      * COPYBOOK : BINC036S - IBERIA CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC036S.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(12).
           05  BINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINC-INSURED-NAME          PIC X(60).
           05  BINC-PORT-OF-DISCHARGE     PIC X(5).
           05  BINC-CANCELLED-FLAG        PIC X.
           05  BINC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINC-REMARKS               PIC X(120).
           05  BINC-PERIL-CODE            PIC X(4).
           05  BINC-BROKER-REF            PIC X(14).
           05  BINC-FILLER          PIC X(20).
