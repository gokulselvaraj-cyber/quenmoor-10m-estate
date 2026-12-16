      * ==================================================================
      * COPYBOOK : SURF04QG - LEVANT FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF04QG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(12).
           05  SURF-CURRENCY-CODE         PIC X(3).
           05  SURF-VOYAGE-REF            PIC X(16).
           05  SURF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURF-COUNTRY-CODE          PIC X(2).
           05  SURF-CARGO-CLASS           PIC X(4).
           05  SURF-CREATED-BY            PIC X(12).
           05  SURF-EFFECTIVE-DATE        PIC 9(8).
           05  SURF-EFFECTIVE-DATE-R REDEFINES SURF-EFFECTIVE-DATE.
               10  SURF-YYYY  PIC 9(4).
               10  SURF-MM    PIC 99.
               10  SURF-DD    PIC 99.
           05  SURF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURF-CREATED-TS            PIC X(26).
           05  SURF-PERIL-CODE            PIC X(4).
           05  SURF-SETTLEMENT-DATE       PIC 9(8).
           05  SURF-SETTLEMENT-DATE-R REDEFINES SURF-SETTLEMENT-DATE.
               10  SURF-YYYY  PIC 9(4).
               10  SURF-MM    PIC 99.
               10  SURF-DD    PIC 99.
           05  SURF-LIEN-FLAG             PIC X.
           05  SURF-FILLER          PIC X(32).
