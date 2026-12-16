      * ==================================================================
      * COPYBOOK : COVF00QU - EMEA FLEET COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVF00QU.
           05  COVF-REC-TYPE        PIC X(2).
           05  COVF-COVERAGE-NO           PIC X(12).
           05  COVF-FLEET-REF             PIC X(12).
           05  COVF-EFFECTIVE-DATE        PIC 9(8).
           05  COVF-EFFECTIVE-DATE-R REDEFINES COVF-EFFECTIVE-DATE.
               10  COVF-YYYY  PIC 9(4).
               10  COVF-MM    PIC 99.
               10  COVF-DD    PIC 99.
           05  COVF-VOYAGE-REF            PIC X(16).
           05  COVF-COUNTRY-CODE          PIC X(2).
           05  COVF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVF-PORT-OF-DISCHARGE     PIC X(5).
           05  COVF-STATUS-CODE           PIC X(3).
           05  COVF-FILLER          PIC X(22).
