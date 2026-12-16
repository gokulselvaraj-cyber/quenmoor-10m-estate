      * ==================================================================
      * COPYBOOK : RECC053B - EMEA1CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC053B.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(10).
           05  RECC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-PRIORITY              PIC S9(9) COMP.
           05  RECC-PORT-OF-DISCHARGE     PIC X(5).
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-LINE-COUNT            PIC S9(9) COMP.
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-FILLER          PIC X(39).
