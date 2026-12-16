      * ==================================================================
      * COPYBOOK : POLC07S0 - GULF1CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC07S0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(12).
           05  POLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLC-PORT-OF-DISCHARGE     PIC X(5).
           05  POLC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLC-CREATED-TS            PIC X(26).
           05  POLC-STATUS-CODE           PIC X(3).
           05  POLC-SURVEYOR-REF          PIC X(12).
           05  POLC-CARGO-CLASS           PIC X(4).
           05  POLC-FILLER          PIC X(16).
