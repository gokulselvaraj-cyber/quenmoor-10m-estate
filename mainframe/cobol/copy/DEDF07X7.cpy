      * ==================================================================
      * COPYBOOK : DEDF07X7 - GULF1FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF07X7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(10).
           05  DEDF-REMARKS               PIC X(120).
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-PERIL-CODE            PIC X(4).
           05  DEDF-COUNTRY-CODE          PIC X(2).
           05  DEDF-CARGO-CLASS           PIC X(4).
           05  DEDF-UPDATED-TS            PIC X(26).
           05  DEDF-VESSEL-NAME           PIC X(40).
           05  DEDF-CONTACT-EMAIL         PIC X(80).
           05  DEDF-VOYAGE-REF            PIC X(16).
           05  DEDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDF-SETTLEMENT-DATE       PIC 9(8).
           05  DEDF-SETTLEMENT-DATE-R REDEFINES DEDF-SETTLEMENT-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-FILLER          PIC X(35).
