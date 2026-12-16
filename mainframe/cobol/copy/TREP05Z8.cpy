      * ==================================================================
      * COPYBOOK : TREP05Z8 - APAC1PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP05Z8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(12).
           05  TREP-CARGO-CLASS           PIC X(4).
           05  TREP-CANCELLED-FLAG        PIC X.
           05  TREP-PERIL-CODE            PIC X(4).
           05  TREP-TREATY-REF            PIC X(12).
           05  TREP-SETTLEMENT-DATE       PIC 9(8).
           05  TREP-SETTLEMENT-DATE-R REDEFINES TREP-SETTLEMENT-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-INSURED-NAME          PIC X(60).
           05  TREP-REMARKS               PIC X(120).
           05  TREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREP-EXPIRY-DATE           PIC 9(8).
           05  TREP-EXPIRY-DATE-R REDEFINES TREP-EXPIRY-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-FILLER          PIC X(36).
