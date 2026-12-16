      * ==================================================================
      * COPYBOOK : PREH085T - GULF1HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH085T.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(16).
           05  PREH-CREATED-TS            PIC X(26).
           05  PREH-STATUS-CODE           PIC X(3).
           05  PREH-BROKER-REF            PIC X(14).
           05  PREH-EXPIRY-DATE           PIC 9(8).
           05  PREH-EXPIRY-DATE-R REDEFINES PREH-EXPIRY-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREH-COUNTRY-CODE          PIC X(2).
           05  PREH-LINE-COUNT            PIC S9(9) COMP.
           05  PREH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREH-EFFECTIVE-DATE        PIC 9(8).
           05  PREH-EFFECTIVE-DATE-R REDEFINES PREH-EFFECTIVE-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-FILLER          PIC X(33).
