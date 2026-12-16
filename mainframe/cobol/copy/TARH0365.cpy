      * ==================================================================
      * COPYBOOK : TARH0365 - IBERIA HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH0365.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(12).
           05  TARH-CREATED-TS            PIC X(26).
           05  TARH-BROKER-REF            PIC X(14).
           05  TARH-PRIORITY              PIC S9(9) COMP.
           05  TARH-EXPIRY-DATE           PIC 9(8).
           05  TARH-EXPIRY-DATE-R REDEFINES TARH-EXPIRY-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-CARGO-CLASS           PIC X(4).
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-REMARKS               PIC X(120).
           05  TARH-UPDATED-TS            PIC X(26).
           05  TARH-TREATY-REF            PIC X(12).
           05  TARH-CREATED-BY            PIC X(12).
           05  TARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARH-FILLER          PIC X(21).
