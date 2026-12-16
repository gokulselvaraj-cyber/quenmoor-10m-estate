      * ==================================================================
      * COPYBOOK : DEDO056V - EMEA1OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO056V.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(10).
           05  DEDO-COUNTRY-CODE          PIC X(2).
           05  DEDO-REMARKS               PIC X(120).
           05  DEDO-CONTACT-EMAIL         PIC X(80).
           05  DEDO-CREATED-TS            PIC X(26).
           05  DEDO-CURRENCY-CODE         PIC X(3).
           05  DEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDO-PRIORITY              PIC S9(9) COMP.
           05  DEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDO-SETTLEMENT-DATE       PIC 9(8).
           05  DEDO-SETTLEMENT-DATE-R REDEFINES DEDO-SETTLEMENT-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-FILLER          PIC X(23).
