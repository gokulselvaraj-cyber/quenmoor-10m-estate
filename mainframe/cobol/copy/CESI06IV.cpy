      * ==================================================================
      * COPYBOOK : CESI06IV - AMER1INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI06IV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(12).
           05  CESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESI-CREATED-TS            PIC X(26).
           05  CESI-PORT-OF-LOADING       PIC X(5).
           05  CESI-EXPIRY-DATE           PIC 9(8).
           05  CESI-EXPIRY-DATE-R REDEFINES CESI-EXPIRY-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-VOYAGE-REF            PIC X(16).
           05  CESI-SETTLEMENT-DATE       PIC 9(8).
           05  CESI-SETTLEMENT-DATE-R REDEFINES CESI-SETTLEMENT-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-UPDATED-TS            PIC X(26).
           05  CESI-SURVEYOR-REF          PIC X(12).
           05  CESI-CURRENCY-CODE         PIC X(3).
           05  CESI-FILLER          PIC X(23).
