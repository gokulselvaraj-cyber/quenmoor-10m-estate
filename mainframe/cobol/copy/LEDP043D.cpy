      * ==================================================================
      * COPYBOOK : LEDP043D - BALTIC PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP043D.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(10).
           05  LEDP-SETTLEMENT-DATE       PIC 9(8).
           05  LEDP-SETTLEMENT-DATE-R REDEFINES LEDP-SETTLEMENT-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-CANCELLED-FLAG        PIC X.
           05  LEDP-BROKER-REF            PIC X(14).
           05  LEDP-EFFECTIVE-DATE        PIC 9(8).
           05  LEDP-EFFECTIVE-DATE-R REDEFINES LEDP-EFFECTIVE-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-COUNTRY-CODE          PIC X(2).
           05  LEDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDP-VOYAGE-REF            PIC X(16).
           05  LEDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDP-TREATY-REF            PIC X(12).
           05  LEDP-EXPIRY-DATE           PIC 9(8).
           05  LEDP-EXPIRY-DATE-R REDEFINES LEDP-EXPIRY-DATE.
               10  LEDP-YYYY  PIC 9(4).
               10  LEDP-MM    PIC 99.
               10  LEDP-DD    PIC 99.
           05  LEDP-FILLER          PIC X(17).
