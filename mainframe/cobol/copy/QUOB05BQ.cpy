      * ==================================================================
      * COPYBOOK : QUOB05BQ - EMEA1BROKER QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOB05BQ.
           05  QUOB-REC-TYPE        PIC X(2).
           05  QUOB-QUOTE-NO              PIC X(12).
           05  QUOB-BROKER-REF            PIC X(10).
           05  QUOB-PORT-OF-LOADING       PIC X(5).
           05  QUOB-CARGO-CLASS           PIC X(4).
           05  QUOB-CREATED-TS            PIC X(26).
           05  QUOB-LIEN-FLAG             PIC X.
           05  QUOB-COUNTRY-CODE          PIC X(2).
           05  QUOB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOB-EXPIRY-DATE           PIC 9(8).
           05  QUOB-EXPIRY-DATE-R REDEFINES QUOB-EXPIRY-DATE.
               10  QUOB-YYYY  PIC 9(4).
               10  QUOB-MM    PIC 99.
               10  QUOB-DD    PIC 99.
           05  QUOB-CREATED-BY            PIC X(12).
           05  QUOB-PERIL-CODE            PIC X(4).
           05  QUOB-VESSEL-NAME           PIC X(40).
           05  QUOB-FILLER          PIC X(30).
