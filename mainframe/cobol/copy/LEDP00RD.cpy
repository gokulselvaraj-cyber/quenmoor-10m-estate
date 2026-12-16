      * ==================================================================
      * COPYBOOK : LEDP00RD - EMEA PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP00RD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(10).
           05  LEDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDP-PORT-OF-LOADING       PIC X(5).
           05  LEDP-COUNTRY-CODE          PIC X(2).
           05  LEDP-CREATED-BY            PIC X(12).
           05  LEDP-EFFECTIVE-DATE        PIC 9(8).
           05  LEDP-EFFECTIVE-DATE-R REDEFINES LEDP-EFFECTIVE-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-UPDATED-TS            PIC X(26).
           05  LEDP-EXPIRY-DATE           PIC 9(8).
           05  LEDP-EXPIRY-DATE-R REDEFINES LEDP-EXPIRY-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-FILLER          PIC X(17).
