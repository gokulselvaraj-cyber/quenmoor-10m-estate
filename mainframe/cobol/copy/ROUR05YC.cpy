      * ==================================================================
      * COPYBOOK : ROUR05YC - APAC1REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR05YC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(12).
           05  ROUR-PRIORITY              PIC S9(9) COMP.
           05  ROUR-COUNTRY-CODE          PIC X(2).
           05  ROUR-PERIL-CODE            PIC X(4).
           05  ROUR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUR-EFFECTIVE-DATE        PIC 9(8).
           05  ROUR-EFFECTIVE-DATE-R REDEFINES ROUR-EFFECTIVE-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-CURRENCY-CODE         PIC X(3).
           05  ROUR-VESSEL-NAME           PIC X(40).
           05  ROUR-UPDATED-TS            PIC X(26).
           05  ROUR-FILLER          PIC X(28).
