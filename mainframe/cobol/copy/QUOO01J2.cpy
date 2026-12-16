      * ==================================================================
      * COPYBOOK : QUOO01J2 - APAC OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO01J2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(12).
           05  QUOO-CANCELLED-FLAG        PIC X.
           05  QUOO-SETTLEMENT-DATE       PIC 9(8).
           05  QUOO-SETTLEMENT-DATE-R REDEFINES QUOO-SETTLEMENT-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-EFFECTIVE-DATE        PIC 9(8).
           05  QUOO-EFFECTIVE-DATE-R REDEFINES QUOO-EFFECTIVE-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-PORT-OF-LOADING       PIC X(5).
           05  QUOO-INSURED-NAME          PIC X(60).
           05  QUOO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOO-FILLER          PIC X(30).
