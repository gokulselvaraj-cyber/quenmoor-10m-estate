      * ==================================================================
      * COPYBOOK : TARH02M5 - NORDIC HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH02M5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(12).
           05  TARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARH-CREATED-TS            PIC X(26).
           05  TARH-SETTLEMENT-DATE       PIC 9(8).
           05  TARH-SETTLEMENT-DATE-R REDEFINES TARH-SETTLEMENT-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-SURVEYOR-REF          PIC X(12).
           05  TARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARH-PERIL-CODE            PIC X(4).
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-VOYAGE-REF            PIC X(16).
           05  TARH-CARGO-CLASS           PIC X(4).
           05  TARH-PORT-OF-DISCHARGE     PIC X(5).
           05  TARH-PORT-OF-LOADING       PIC X(5).
           05  TARH-EXPIRY-DATE           PIC 9(8).
           05  TARH-EXPIRY-DATE-R REDEFINES TARH-EXPIRY-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-FILLER          PIC X(21).
