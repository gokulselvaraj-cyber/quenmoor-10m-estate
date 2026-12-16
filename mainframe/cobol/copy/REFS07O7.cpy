      * ==================================================================
      * COPYBOOK : REFS07O7 - IBERIA1STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS07O7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFS-REMARKS               PIC X(120).
           05  REFS-EFFECTIVE-DATE        PIC 9(8).
           05  REFS-EFFECTIVE-DATE-R REDEFINES REFS-EFFECTIVE-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-CURRENCY-CODE         PIC X(3).
           05  REFS-LINE-COUNT            PIC S9(9) COMP.
           05  REFS-CREATED-BY            PIC X(12).
           05  REFS-EXPIRY-DATE           PIC 9(8).
           05  REFS-EXPIRY-DATE-R REDEFINES REFS-EXPIRY-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-PERIL-CODE            PIC X(4).
           05  REFS-FILLER          PIC X(23).
