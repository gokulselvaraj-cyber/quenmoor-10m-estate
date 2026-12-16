      * ==================================================================
      * COPYBOOK : STAH01W9 - AMER HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH01W9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(10).
           05  STAH-EFFECTIVE-DATE        PIC 9(8).
           05  STAH-EFFECTIVE-DATE-R REDEFINES STAH-EFFECTIVE-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-BROKER-REF            PIC X(14).
           05  STAH-PORT-OF-DISCHARGE     PIC X(5).
           05  STAH-CURRENCY-CODE         PIC X(3).
           05  STAH-REMARKS               PIC X(120).
           05  STAH-COUNTRY-CODE          PIC X(2).
           05  STAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAH-FILLER          PIC X(25).
