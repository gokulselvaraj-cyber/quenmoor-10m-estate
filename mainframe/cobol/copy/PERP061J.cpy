      * ==================================================================
      * COPYBOOK : PERP061J - APAC1PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP061J.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(12).
           05  PERP-CARGO-CLASS           PIC X(4).
           05  PERP-UPDATED-TS            PIC X(26).
           05  PERP-EXPIRY-DATE           PIC 9(8).
           05  PERP-EXPIRY-DATE-R REDEFINES PERP-EXPIRY-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-TREATY-REF            PIC X(12).
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERP-SURVEYOR-REF          PIC X(12).
           05  PERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERP-CANCELLED-FLAG        PIC X.
           05  PERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERP-FILLER          PIC X(23).
