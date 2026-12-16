      * ==================================================================
      * COPYBOOK : PREM073H - NORDIC1MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM073H.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(10).
           05  PREM-UPDATED-TS            PIC X(26).
           05  PREM-CREATED-BY            PIC X(12).
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-CURRENCY-CODE         PIC X(3).
           05  PREM-VOYAGE-REF            PIC X(16).
           05  PREM-EFFECTIVE-DATE        PIC 9(8).
           05  PREM-EFFECTIVE-DATE-R REDEFINES PREM-EFFECTIVE-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREM-PORT-OF-DISCHARGE     PIC X(5).
           05  PREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREM-FILLER          PIC X(21).
