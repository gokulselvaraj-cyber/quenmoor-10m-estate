      * ==================================================================
      * COPYBOOK : ALLH042M - BALTIC HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH042M.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(10).
           05  ALLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLH-CREATED-TS            PIC X(26).
           05  ALLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLH-COUNTRY-CODE          PIC X(2).
           05  ALLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLH-EFFECTIVE-DATE        PIC 9(8).
           05  ALLH-EFFECTIVE-DATE-R REDEFINES ALLH-EFFECTIVE-DATE.
               10  ALLH-YYYY  PIC 9(4).
               10  ALLH-MM    PIC 99.
               10  ALLH-DD    PIC 99.
           05  ALLH-EXPIRY-DATE           PIC 9(8).
           05  ALLH-EXPIRY-DATE-R REDEFINES ALLH-EXPIRY-DATE.
               10  ALLH-YYYY  PIC 9(4).
               10  ALLH-MM    PIC 99.
               10  ALLH-DD    PIC 99.
           05  ALLH-VOYAGE-REF            PIC X(16).
           05  ALLH-FILLER          PIC X(38).
