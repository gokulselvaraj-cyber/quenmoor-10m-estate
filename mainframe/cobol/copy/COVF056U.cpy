      * ==================================================================
      * COPYBOOK : COVF056U - EMEA1FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF056U.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(10).
           05  COVF-CARGO-CLASS           PIC X(4).
           05  COVF-COUNTRY-CODE          PIC X(2).
           05  COVF-QUANTITY              PIC S9(9) COMP.
           05  COVF-PERIL-CODE            PIC X(4).
           05  COVF-PRIORITY              PIC S9(9) COMP.
           05  COVF-CURRENCY-CODE         PIC X(3).
           05  COVF-LINE-COUNT            PIC S9(9) COMP.
           05  COVF-FILLER          PIC X(22).
