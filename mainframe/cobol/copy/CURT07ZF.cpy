      * ==================================================================
      * COPYBOOK : CURT07ZF - GULF1TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT07ZF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(16).
           05  CURT-PERIL-CODE            PIC X(4).
           05  CURT-INSURED-NAME          PIC X(60).
           05  CURT-PRIORITY              PIC S9(9) COMP.
           05  CURT-STATUS-CODE           PIC X(3).
           05  CURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURT-TREATY-REF            PIC X(12).
           05  CURT-VESSEL-NAME           PIC X(40).
           05  CURT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURT-FILLER          PIC X(19).
