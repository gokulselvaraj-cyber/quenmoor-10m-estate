      * ==================================================================
      * COPYBOOK : POLC0780 - IBERIA1CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC0780.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(10).
           05  POLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLC-TREATY-REF            PIC X(12).
           05  POLC-STATUS-CODE           PIC X(3).
           05  POLC-LIEN-FLAG             PIC X.
           05  POLC-PORT-OF-LOADING       PIC X(5).
           05  POLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLC-APPROVED-FLAG         PIC X.
           05  POLC-FILLER          PIC X(16).
