      * ==================================================================
      * COPYBOOK : TARM01JT - APAC MARINE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARM01JT.
           05  TARM-REC-TYPE        PIC X(2).
           05  TARM-TARIFF-NO             PIC X(12).
           05  TARM-MARINE-REF            PIC X(16).
           05  TARM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARM-QUANTITY              PIC S9(9) COMP.
           05  TARM-CREATED-TS            PIC X(26).
           05  TARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARM-EFFECTIVE-DATE        PIC 9(8).
           05  TARM-EFFECTIVE-DATE-R REDEFINES TARM-EFFECTIVE-DATE.
               10  TARM-YYYY  PIC 9(4).
               10  TARM-MM    PIC 99.
               10  TARM-DD    PIC 99.
           05  TARM-COUNTRY-CODE          PIC X(2).
           05  TARM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARM-STATUS-CODE           PIC X(3).
           05  TARM-FILLER          PIC X(33).
