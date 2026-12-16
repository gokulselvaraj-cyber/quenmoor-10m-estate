      * ==================================================================
      * COPYBOOK : DEPO0189 - APAC OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO0189.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(10).
           05  DEPO-SETTLEMENT-DATE       PIC 9(8).
           05  DEPO-SETTLEMENT-DATE-R REDEFINES DEPO-SETTLEMENT-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-CREATED-TS            PIC X(26).
           05  DEPO-CREATED-BY            PIC X(12).
           05  DEPO-PERIL-CODE            PIC X(4).
           05  DEPO-SURVEYOR-REF          PIC X(12).
           05  DEPO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPO-CONTACT-EMAIL         PIC X(80).
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-EXPIRY-DATE           PIC 9(8).
           05  DEPO-EXPIRY-DATE-R REDEFINES DEPO-EXPIRY-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-FILLER          PIC X(25).
