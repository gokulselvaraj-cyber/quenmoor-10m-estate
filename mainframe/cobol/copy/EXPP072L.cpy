      * ==================================================================
      * COPYBOOK : EXPP072L - NORDIC1PROJECT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPP072L.
           05  EXPP-REC-TYPE        PIC X(2).
           05  EXPP-EXPOSURE-NO           PIC X(12).
           05  EXPP-PROJECT-REF           PIC X(12).
           05  EXPP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPP-REMARKS               PIC X(120).
           05  EXPP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPP-CARGO-CLASS           PIC X(4).
           05  EXPP-VOYAGE-REF            PIC X(16).
           05  EXPP-SETTLEMENT-DATE       PIC 9(8).
           05  EXPP-SETTLEMENT-DATE-R REDEFINES EXPP-SETTLEMENT-DATE.
               10  EXPP-YYYY  PIC 9(4).
               10  EXPP-MM    PIC 99.
               10  EXPP-DD    PIC 99.
           05  EXPP-EFFECTIVE-DATE        PIC 9(8).
           05  EXPP-EFFECTIVE-DATE-R REDEFINES EXPP-EFFECTIVE-DATE.
               10  EXPP-YYYY  PIC 9(4).
               10  EXPP-MM    PIC 99.
               10  EXPP-DD    PIC 99.
           05  EXPP-EXPIRY-DATE           PIC 9(8).
           05  EXPP-EXPIRY-DATE-R REDEFINES EXPP-EXPIRY-DATE.
               10  EXPP-YYYY  PIC 9(4).
               10  EXPP-MM    PIC 99.
               10  EXPP-DD    PIC 99.
           05  EXPP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPP-CURRENCY-CODE         PIC X(3).
           05  EXPP-PERIL-CODE            PIC X(4).
           05  EXPP-UPDATED-TS            PIC X(26).
           05  EXPP-FILLER          PIC X(37).
