      * ==================================================================
      * COPYBOOK : LEDL0451 - BALTIC LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL0451.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(16).
           05  LEDL-EFFECTIVE-DATE        PIC 9(8).
           05  LEDL-EFFECTIVE-DATE-R REDEFINES LEDL-EFFECTIVE-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDL-REMARKS               PIC X(120).
           05  LEDL-VOYAGE-REF            PIC X(16).
           05  LEDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDL-VESSEL-NAME           PIC X(40).
           05  LEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDL-CREATED-TS            PIC X(26).
           05  LEDL-EXPIRY-DATE           PIC 9(8).
           05  LEDL-EXPIRY-DATE-R REDEFINES LEDL-EXPIRY-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-PORT-OF-LOADING       PIC X(5).
           05  LEDL-FILLER          PIC X(29).
