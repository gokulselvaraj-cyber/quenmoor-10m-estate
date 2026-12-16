      * ==================================================================
      * COPYBOOK : COVL04G6 - LEVANT LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL04G6.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(12).
           05  COVL-QUANTITY              PIC S9(9) COMP.
           05  COVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVL-VESSEL-NAME           PIC X(40).
           05  COVL-LIEN-FLAG             PIC X.
           05  COVL-INSURED-NAME          PIC X(60).
           05  COVL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVL-FILLER          PIC X(22).
