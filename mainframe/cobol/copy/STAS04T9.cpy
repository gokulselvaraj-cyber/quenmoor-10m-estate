      * ==================================================================
      * COPYBOOK : STAS04T9 - LEVANT STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS04T9.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(10).
           05  STAS-SETTLEMENT-DATE       PIC 9(8).
           05  STAS-SETTLEMENT-DATE-R REDEFINES STAS-SETTLEMENT-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAS-STATUS-CODE           PIC X(3).
           05  STAS-INSURED-NAME          PIC X(60).
           05  STAS-PERIL-CODE            PIC X(4).
           05  STAS-CURRENCY-CODE         PIC X(3).
           05  STAS-CREATED-BY            PIC X(12).
           05  STAS-EFFECTIVE-DATE        PIC 9(8).
           05  STAS-EFFECTIVE-DATE-R REDEFINES STAS-EFFECTIVE-DATE.
               10  STAS-YYYY  PIC 9(4).
               10  STAS-MM    PIC 99.
               10  STAS-DD    PIC 99.
           05  STAS-FILLER          PIC X(37).
