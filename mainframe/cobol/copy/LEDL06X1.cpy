      * ==================================================================
      * COPYBOOK : LEDL06X1 - NORDIC1LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL06X1.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(12).
           05  LEDL-VOYAGE-REF            PIC X(16).
           05  LEDL-SURVEYOR-REF          PIC X(12).
           05  LEDL-LIEN-FLAG             PIC X.
           05  LEDL-UPDATED-TS            PIC X(26).
           05  LEDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDL-CREATED-TS            PIC X(26).
           05  LEDL-CURRENCY-CODE         PIC X(3).
           05  LEDL-PERIL-CODE            PIC X(4).
           05  LEDL-INSURED-NAME          PIC X(60).
           05  LEDL-CARGO-CLASS           PIC X(4).
           05  LEDL-EXPIRY-DATE           PIC 9(8).
           05  LEDL-EXPIRY-DATE-R REDEFINES LEDL-EXPIRY-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-PRIORITY              PIC S9(9) COMP.
           05  LEDL-FILLER          PIC X(29).
