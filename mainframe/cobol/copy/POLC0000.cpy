      * ==================================================================
      * COPYBOOK : POLC0000 - CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC0000.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(16).
           05  POLC-CREATED-TS            PIC X(26).
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLC-SETTLEMENT-DATE       PIC 9(8).
           05  POLC-SETTLEMENT-DATE-R REDEFINES POLC-SETTLEMENT-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-PORT-OF-DISCHARGE     PIC X(5).
           05  POLC-CANCELLED-FLAG        PIC X.
           05  POLC-CURRENCY-CODE         PIC X(3).
           05  POLC-LIEN-FLAG             PIC X.
           05  POLC-FILLER          PIC X(16).
