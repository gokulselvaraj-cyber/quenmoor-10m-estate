      * ==================================================================
      * COPYBOOK : COVO07GI - IBERIA1OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO07GI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(10).
           05  COVO-TREATY-REF            PIC X(12).
           05  COVO-STATUS-CODE           PIC X(3).
           05  COVO-SURVEYOR-REF          PIC X(12).
           05  COVO-PRIORITY              PIC S9(9) COMP.
           05  COVO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVO-PORT-OF-LOADING       PIC X(5).
           05  COVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVO-QUANTITY              PIC S9(9) COMP.
           05  COVO-VOYAGE-REF            PIC X(16).
           05  COVO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVO-FILLER          PIC X(34).
