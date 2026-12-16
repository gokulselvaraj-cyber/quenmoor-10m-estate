      * ==================================================================
      * COPYBOOK : COVB0696 - AMER1BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB0696.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(10).
           05  COVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVB-UPDATED-TS            PIC X(26).
           05  COVB-LINE-COUNT            PIC S9(9) COMP.
           05  COVB-PRIORITY              PIC S9(9) COMP.
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVB-PERIL-CODE            PIC X(4).
           05  COVB-FILLER          PIC X(34).
