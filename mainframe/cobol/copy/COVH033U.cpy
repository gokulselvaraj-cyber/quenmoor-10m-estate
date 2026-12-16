      * ==================================================================
      * COPYBOOK : COVH033U - IBERIA HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH033U.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(12).
           05  COVH-VESSEL-NAME           PIC X(40).
           05  COVH-INSURED-NAME          PIC X(60).
           05  COVH-PORT-OF-LOADING       PIC X(5).
           05  COVH-CARGO-CLASS           PIC X(4).
           05  COVH-PRIORITY              PIC S9(9) COMP.
           05  COVH-EXPIRY-DATE           PIC 9(8).
           05  COVH-EXPIRY-DATE-R REDEFINES COVH-EXPIRY-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-COUNTRY-CODE          PIC X(2).
           05  COVH-CREATED-BY            PIC X(12).
           05  COVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVH-SETTLEMENT-DATE       PIC 9(8).
           05  COVH-SETTLEMENT-DATE-R REDEFINES COVH-SETTLEMENT-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVH-SURVEYOR-REF          PIC X(12).
           05  COVH-FILLER          PIC X(34).
