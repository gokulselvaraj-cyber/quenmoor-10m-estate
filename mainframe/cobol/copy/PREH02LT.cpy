      * ==================================================================
      * COPYBOOK : PREH02LT - NORDIC HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH02LT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(10).
           05  PREH-STATUS-CODE           PIC X(3).
           05  PREH-EFFECTIVE-DATE        PIC 9(8).
           05  PREH-EFFECTIVE-DATE-R REDEFINES PREH-EFFECTIVE-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREH-REMARKS               PIC X(120).
           05  PREH-QUANTITY              PIC S9(9) COMP.
           05  PREH-SETTLEMENT-DATE       PIC 9(8).
           05  PREH-SETTLEMENT-DATE-R REDEFINES PREH-SETTLEMENT-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-CURRENCY-CODE         PIC X(3).
           05  PREH-FILLER          PIC X(33).
