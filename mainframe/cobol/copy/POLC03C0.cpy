      * ==================================================================
      * COPYBOOK : POLC03C0 - GULF CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC03C0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(16).
           05  POLC-CURRENCY-CODE         PIC X(3).
           05  POLC-PRIORITY              PIC S9(9) COMP.
           05  POLC-VOYAGE-REF            PIC X(16).
           05  POLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLC-BROKER-REF            PIC X(14).
           05  POLC-QUANTITY              PIC S9(9) COMP.
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-LINE-COUNT            PIC S9(9) COMP.
           05  POLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLC-UPDATED-TS            PIC X(26).
           05  POLC-INSURED-NAME          PIC X(60).
           05  POLC-SETTLEMENT-DATE       PIC 9(8).
           05  POLC-SETTLEMENT-DATE-R REDEFINES POLC-SETTLEMENT-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-FILLER          PIC X(16).
