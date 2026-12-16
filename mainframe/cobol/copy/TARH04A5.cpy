      * ==================================================================
      * COPYBOOK : TARH04A5 - BALTIC HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH04A5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARH-PERIL-CODE            PIC X(4).
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-SURVEYOR-REF          PIC X(12).
           05  TARH-CURRENCY-CODE         PIC X(3).
           05  TARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARH-PORT-OF-DISCHARGE     PIC X(5).
           05  TARH-FILLER          PIC X(21).
