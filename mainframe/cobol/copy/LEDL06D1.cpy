      * ==================================================================
      * COPYBOOK : LEDL06D1 - AMER1LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL06D1.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(12).
           05  LEDL-QUANTITY              PIC S9(9) COMP.
           05  LEDL-SURVEYOR-REF          PIC X(12).
           05  LEDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDL-EXPIRY-DATE           PIC 9(8).
           05  LEDL-EXPIRY-DATE-R REDEFINES LEDL-EXPIRY-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDL-CREATED-BY            PIC X(12).
           05  LEDL-COUNTRY-CODE          PIC X(2).
           05  LEDL-VOYAGE-REF            PIC X(16).
           05  LEDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDL-LIEN-FLAG             PIC X.
           05  LEDL-FILLER          PIC X(29).
