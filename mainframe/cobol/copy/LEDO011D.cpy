      * ==================================================================
      * COPYBOOK : LEDO011D - EMEA OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO011D.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(10).
           05  LEDO-CARGO-CLASS           PIC X(4).
           05  LEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-TREATY-REF            PIC X(12).
           05  LEDO-INSURED-NAME          PIC X(60).
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-PRIORITY              PIC S9(9) COMP.
           05  LEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDO-FILLER          PIC X(17).
