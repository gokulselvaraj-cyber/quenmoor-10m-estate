      * ==================================================================
      * COPYBOOK : CESO0587 - EMEA1OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO0587.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(12).
           05  CESO-REMARKS               PIC X(120).
           05  CESO-PERIL-CODE            PIC X(4).
           05  CESO-EFFECTIVE-DATE        PIC 9(8).
           05  CESO-EFFECTIVE-DATE-R REDEFINES CESO-EFFECTIVE-DATE.
               10  CESO-YYYY  PIC 9(4).
               10  CESO-MM    PIC 99.
               10  CESO-DD    PIC 99.
           05  CESO-CURRENCY-CODE         PIC X(3).
           05  CESO-COUNTRY-CODE          PIC X(2).
           05  CESO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESO-APPROVED-FLAG         PIC X.
           05  CESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESO-FILLER          PIC X(23).
