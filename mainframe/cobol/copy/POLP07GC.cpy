      * ==================================================================
      * COPYBOOK : POLP07GC - IBERIA1PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP07GC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(16).
           05  POLP-LINE-COUNT            PIC S9(9) COMP.
           05  POLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-VESSEL-NAME           PIC X(40).
           05  POLP-UPDATED-TS            PIC X(26).
           05  POLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLP-APPROVED-FLAG         PIC X.
           05  POLP-CARGO-CLASS           PIC X(4).
           05  POLP-CANCELLED-FLAG        PIC X.
           05  POLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLP-REMARKS               PIC X(120).
           05  POLP-BROKER-REF            PIC X(14).
           05  POLP-FILLER          PIC X(28).
