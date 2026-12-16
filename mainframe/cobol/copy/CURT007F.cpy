      * ==================================================================
      * COPYBOOK : CURT007F - TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT007F.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(16).
           05  CURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURT-CARGO-CLASS           PIC X(4).
           05  CURT-PORT-OF-DISCHARGE     PIC X(5).
           05  CURT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURT-TREATY-REF            PIC X(12).
           05  CURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURT-PRIORITY              PIC S9(9) COMP.
           05  CURT-FILLER          PIC X(19).
