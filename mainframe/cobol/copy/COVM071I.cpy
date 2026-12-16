      * ==================================================================
      * COPYBOOK : COVM071I - NORDIC1MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM071I.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(16).
           05  COVM-VOYAGE-REF            PIC X(16).
           05  COVM-COUNTRY-CODE          PIC X(2).
           05  COVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVM-QUANTITY              PIC S9(9) COMP.
           05  COVM-CURRENCY-CODE         PIC X(3).
           05  COVM-PORT-OF-DISCHARGE     PIC X(5).
           05  COVM-VESSEL-NAME           PIC X(40).
           05  COVM-CREATED-BY            PIC X(12).
           05  COVM-UPDATED-TS            PIC X(26).
           05  COVM-FILLER          PIC X(22).
