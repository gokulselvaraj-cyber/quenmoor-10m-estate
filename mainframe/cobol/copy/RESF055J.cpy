      * ==================================================================
      * COPYBOOK : RESF055J - EMEA1FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF055J.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(10).
           05  RESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESF-VESSEL-NAME           PIC X(40).
           05  RESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESF-INSURED-NAME          PIC X(60).
           05  RESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESF-QUANTITY              PIC S9(9) COMP.
           05  RESF-FILLER          PIC X(23).
