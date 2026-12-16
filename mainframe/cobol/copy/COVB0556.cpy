      * ==================================================================
      * COPYBOOK : COVB0556 - EMEA1BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB0556.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(16).
           05  COVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVB-UPDATED-TS            PIC X(26).
           05  COVB-INSURED-NAME          PIC X(60).
           05  COVB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-VOYAGE-REF            PIC X(16).
           05  COVB-EFFECTIVE-DATE        PIC 9(8).
           05  COVB-EFFECTIVE-DATE-R REDEFINES COVB-EFFECTIVE-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-EXPIRY-DATE           PIC 9(8).
           05  COVB-EXPIRY-DATE-R REDEFINES COVB-EXPIRY-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-CREATED-BY            PIC X(12).
           05  COVB-FILLER          PIC X(34).
