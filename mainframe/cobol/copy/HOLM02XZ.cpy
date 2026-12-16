      * ==================================================================
      * COPYBOOK : HOLM02XZ - IBERIA MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM02XZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(10).
           05  HOLM-CARGO-CLASS           PIC X(4).
           05  HOLM-PRIORITY              PIC S9(9) COMP.
           05  HOLM-PERIL-CODE            PIC X(4).
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLM-INSURED-NAME          PIC X(60).
           05  HOLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLM-FILLER          PIC X(39).
