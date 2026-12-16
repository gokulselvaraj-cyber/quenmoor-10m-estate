      * ==================================================================
      * COPYBOOK : CLAH03C1 - GULF HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH03C1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-REMARKS               PIC X(120).
           05  CLAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAH-CARGO-CLASS           PIC X(4).
           05  CLAH-CURRENCY-CODE         PIC X(3).
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAH-SETTLEMENT-DATE       PIC 9(8).
           05  CLAH-SETTLEMENT-DATE-R REDEFINES CLAH-SETTLEMENT-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-EFFECTIVE-DATE        PIC 9(8).
           05  CLAH-EFFECTIVE-DATE-R REDEFINES CLAH-EFFECTIVE-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-EXPIRY-DATE           PIC 9(8).
           05  CLAH-EXPIRY-DATE-R REDEFINES CLAH-EXPIRY-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-COUNTRY-CODE          PIC X(2).
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-FILLER          PIC X(17).
