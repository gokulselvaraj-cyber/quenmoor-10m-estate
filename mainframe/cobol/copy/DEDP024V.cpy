      * ==================================================================
      * COPYBOOK : DEDP024V - AMER PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP024V.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-INSURED-NAME          PIC X(60).
           05  DEDP-STATUS-CODE           PIC X(3).
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-CARGO-CLASS           PIC X(4).
           05  DEDP-VESSEL-NAME           PIC X(40).
           05  DEDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDP-SETTLEMENT-DATE       PIC 9(8).
           05  DEDP-SETTLEMENT-DATE-R REDEFINES DEDP-SETTLEMENT-DATE.
               10  DEDP-YYYY  PIC 9(4).
               10  DEDP-MM    PIC 99.
               10  DEDP-DD    PIC 99.
           05  DEDP-PERIL-CODE            PIC X(4).
           05  DEDP-CONTACT-EMAIL         PIC X(80).
           05  DEDP-SURVEYOR-REF          PIC X(12).
           05  DEDP-FILLER          PIC X(23).
