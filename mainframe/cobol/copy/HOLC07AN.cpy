      * ==================================================================
      * COPYBOOK : HOLC07AN - IBERIA1CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC07AN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-BROKER-REF            PIC X(14).
           05  HOLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLC-UPDATED-TS            PIC X(26).
           05  HOLC-LINE-COUNT            PIC S9(9) COMP.
           05  HOLC-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-CREATED-BY            PIC X(12).
           05  HOLC-PERIL-CODE            PIC X(4).
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-TREATY-REF            PIC X(12).
           05  HOLC-FILLER          PIC X(39).
