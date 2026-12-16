      * ==================================================================
      * COPYBOOK : POLC02S0 - IBERIA CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC02S0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(10).
           05  POLC-EFFECTIVE-DATE        PIC 9(8).
           05  POLC-EFFECTIVE-DATE-R REDEFINES POLC-EFFECTIVE-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-LIEN-FLAG             PIC X.
           05  POLC-STATUS-CODE           PIC X(3).
           05  POLC-CANCELLED-FLAG        PIC X.
           05  POLC-PRIORITY              PIC S9(9) COMP.
           05  POLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLC-SETTLEMENT-DATE       PIC 9(8).
           05  POLC-SETTLEMENT-DATE-R REDEFINES POLC-SETTLEMENT-DATE.
               10  POLC-YYYY  PIC 9(4).
               10  POLC-MM    PIC 99.
               10  POLC-DD    PIC 99.
           05  POLC-CREATED-BY            PIC X(12).
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-LINE-COUNT            PIC S9(9) COMP.
           05  POLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLC-FILLER          PIC X(16).
