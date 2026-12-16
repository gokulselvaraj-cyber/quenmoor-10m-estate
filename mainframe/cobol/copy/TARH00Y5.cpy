      * ==================================================================
      * COPYBOOK : TARH00Y5 - EMEA HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH00Y5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARH-LINE-COUNT            PIC S9(9) COMP.
           05  TARH-VESSEL-NAME           PIC X(40).
           05  TARH-BROKER-REF            PIC X(14).
           05  TARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARH-CREATED-TS            PIC X(26).
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-SETTLEMENT-DATE       PIC 9(8).
           05  TARH-SETTLEMENT-DATE-R REDEFINES TARH-SETTLEMENT-DATE.
               10  TARH-YYYY  PIC 9(4).
               10  TARH-MM    PIC 99.
               10  TARH-DD    PIC 99.
           05  TARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARH-FILLER          PIC X(21).
