      * ==================================================================
      * COPYBOOK : DEDB01RJ - AMER BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB01RJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(10).
           05  DEDB-CREATED-BY            PIC X(12).
           05  DEDB-QUANTITY              PIC S9(9) COMP.
           05  DEDB-EFFECTIVE-DATE        PIC 9(8).
           05  DEDB-EFFECTIVE-DATE-R REDEFINES DEDB-EFFECTIVE-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-UPDATED-TS            PIC X(26).
           05  DEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDB-SETTLEMENT-DATE       PIC 9(8).
           05  DEDB-SETTLEMENT-DATE-R REDEFINES DEDB-SETTLEMENT-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-STATUS-CODE           PIC X(3).
           05  DEDB-CONTACT-EMAIL         PIC X(80).
           05  DEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDB-PERIL-CODE            PIC X(4).
           05  DEDB-FILLER          PIC X(23).
