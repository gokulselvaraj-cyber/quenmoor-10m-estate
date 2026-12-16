      * ==================================================================
      * COPYBOOK : COVB02X6 - IBERIA BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB02X6.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(10).
           05  COVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVB-CREATED-BY            PIC X(12).
           05  COVB-APPROVED-FLAG         PIC X.
           05  COVB-PRIORITY              PIC S9(9) COMP.
           05  COVB-QUANTITY              PIC S9(9) COMP.
           05  COVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVB-PERIL-CODE            PIC X(4).
           05  COVB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVB-REMARKS               PIC X(120).
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-CARGO-CLASS           PIC X(4).
           05  COVB-CURRENCY-CODE         PIC X(3).
           05  COVB-FILLER          PIC X(34).
