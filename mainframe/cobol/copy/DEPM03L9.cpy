      * ==================================================================
      * COPYBOOK : DEPM03L9 - GULF MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM03L9.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(10).
           05  DEPM-PERIL-CODE            PIC X(4).
           05  DEPM-LIEN-FLAG             PIC X.
           05  DEPM-CREATED-TS            PIC X(26).
           05  DEPM-BROKER-REF            PIC X(14).
           05  DEPM-CONTACT-EMAIL         PIC X(80).
           05  DEPM-INSURED-NAME          PIC X(60).
           05  DEPM-CARGO-CLASS           PIC X(4).
           05  DEPM-COUNTRY-CODE          PIC X(2).
           05  DEPM-CURRENCY-CODE         PIC X(3).
           05  DEPM-VOYAGE-REF            PIC X(16).
           05  DEPM-SETTLEMENT-DATE       PIC 9(8).
           05  DEPM-SETTLEMENT-DATE-R REDEFINES DEPM-SETTLEMENT-DATE.
               10  DEPM-YYYY  PIC 9(4).
               10  DEPM-MM    PIC 99.
               10  DEPM-DD    PIC 99.
           05  DEPM-FILLER          PIC X(37).
