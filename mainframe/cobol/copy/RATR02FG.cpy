      * ==================================================================
      * COPYBOOK : RATR02FG - NORDIC REINSURANCE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATR02FG.
           05  RATR-REC-TYPE        PIC X(2).
           05  RATR-RATE-NO               PIC X(12).
           05  RATR-REINSURANCE-REF       PIC X(16).
           05  RATR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATR-CURRENCY-CODE         PIC X(3).
           05  RATR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATR-LINE-COUNT            PIC S9(9) COMP.
           05  RATR-COUNTRY-CODE          PIC X(2).
           05  RATR-CREATED-TS            PIC X(26).
           05  RATR-FILLER          PIC X(20).
