      * ==================================================================
      * COPYBOOK : CESF01AJ - APAC FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF01AJ.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(10).
           05  CESF-EXPIRY-DATE           PIC 9(8).
           05  CESF-EXPIRY-DATE-R REDEFINES CESF-EXPIRY-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-PORT-OF-LOADING       PIC X(5).
           05  CESF-PERIL-CODE            PIC X(4).
           05  CESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESF-CREATED-BY            PIC X(12).
           05  CESF-SETTLEMENT-DATE       PIC 9(8).
           05  CESF-SETTLEMENT-DATE-R REDEFINES CESF-SETTLEMENT-DATE.
               10  CESF-YYYY  PIC 9(4).
               10  CESF-MM    PIC 99.
               10  CESF-DD    PIC 99.
           05  CESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESF-FILLER          PIC X(35).
