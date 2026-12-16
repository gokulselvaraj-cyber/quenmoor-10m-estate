      * ==================================================================
      * COPYBOOK : TARH04U5 - LEVANT HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH04U5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(10).
           05  TARH-REMARKS               PIC X(120).
           05  TARH-SETTLEMENT-DATE       PIC 9(8).
           05  TARH-SETTLEMENT-DATE-R REDEFINES TARH-SETTLEMENT-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-SURVEYOR-REF          PIC X(12).
           05  TARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARH-CREATED-TS            PIC X(26).
           05  TARH-EFFECTIVE-DATE        PIC 9(8).
           05  TARH-EFFECTIVE-DATE-R REDEFINES TARH-EFFECTIVE-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-PORT-OF-LOADING       PIC X(5).
           05  TARH-PRIORITY              PIC S9(9) COMP.
           05  TARH-FILLER          PIC X(21).
