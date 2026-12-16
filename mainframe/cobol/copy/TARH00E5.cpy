      * ==================================================================
      * COPYBOOK : TARH00E5 - HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH00E5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-CURRENCY-CODE         PIC X(3).
           05  TARH-CREATED-TS            PIC X(26).
           05  TARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARH-VESSEL-NAME           PIC X(40).
           05  TARH-CREATED-BY            PIC X(12).
           05  TARH-TREATY-REF            PIC X(12).
           05  TARH-APPROVED-FLAG         PIC X.
           05  TARH-PORT-OF-DISCHARGE     PIC X(5).
           05  TARH-CANCELLED-FLAG        PIC X.
           05  TARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARH-FILLER          PIC X(21).
