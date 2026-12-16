      * ==================================================================
      * COPYBOOK : RECC02VB - IBERIA CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC02VB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-SURVEYOR-REF          PIC X(12).
           05  RECC-PORT-OF-LOADING       PIC X(5).
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-LINE-COUNT            PIC S9(9) COMP.
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-FILLER          PIC X(39).
