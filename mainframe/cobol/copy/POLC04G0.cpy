      * ==================================================================
      * COPYBOOK : POLC04G0 - LEVANT CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC04G0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(12).
           05  POLC-LINE-COUNT            PIC S9(9) COMP.
           05  POLC-PRIORITY              PIC S9(9) COMP.
           05  POLC-TREATY-REF            PIC X(12).
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-STATUS-CODE           PIC X(3).
           05  POLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLC-BROKER-REF            PIC X(14).
           05  POLC-UPDATED-TS            PIC X(26).
           05  POLC-REMARKS               PIC X(120).
           05  POLC-CREATED-BY            PIC X(12).
           05  POLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLC-FILLER          PIC X(16).
