      * ==================================================================
      * COPYBOOK : POLC0280 - NORDIC CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC0280.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(16).
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLC-CREATED-BY            PIC X(12).
           05  POLC-COUNTRY-CODE          PIC X(2).
           05  POLC-APPROVED-FLAG         PIC X.
           05  POLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLC-CURRENCY-CODE         PIC X(3).
           05  POLC-INSURED-NAME          PIC X(60).
           05  POLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLC-LINE-COUNT            PIC S9(9) COMP.
           05  POLC-FILLER          PIC X(16).
