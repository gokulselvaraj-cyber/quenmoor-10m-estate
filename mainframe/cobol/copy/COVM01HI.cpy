      * ==================================================================
      * COPYBOOK : COVM01HI - APAC MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM01HI.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(12).
           05  COVM-SETTLEMENT-DATE       PIC 9(8).
           05  COVM-SETTLEMENT-DATE-R REDEFINES COVM-SETTLEMENT-DATE.
               10  COVM-YYYY  PIC 9(4).
               10  COVM-MM    PIC 99.
               10  COVM-DD    PIC 99.
           05  COVM-INSURED-NAME          PIC X(60).
           05  COVM-PORT-OF-DISCHARGE     PIC X(5).
           05  COVM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVM-PORT-OF-LOADING       PIC X(5).
           05  COVM-VESSEL-NAME           PIC X(40).
           05  COVM-FILLER          PIC X(22).
