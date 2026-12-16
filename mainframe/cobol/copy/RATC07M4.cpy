      * ==================================================================
      * COPYBOOK : RATC07M4 - IBERIA1CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC07M4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(10).
           05  RATC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATC-EXPIRY-DATE           PIC 9(8).
           05  RATC-EXPIRY-DATE-R REDEFINES RATC-EXPIRY-DATE.
               10  RATC-YYYY  PIC 9(4).
               10  RATC-MM    PIC 99.
               10  RATC-DD    PIC 99.
           05  RATC-TREATY-REF            PIC X(12).
           05  RATC-PERIL-CODE            PIC X(4).
           05  RATC-COUNTRY-CODE          PIC X(2).
           05  RATC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATC-SETTLEMENT-DATE       PIC 9(8).
           05  RATC-SETTLEMENT-DATE-R REDEFINES RATC-SETTLEMENT-DATE.
               10  RATC-YYYY  PIC 9(4).
               10  RATC-MM    PIC 99.
               10  RATC-DD    PIC 99.
           05  RATC-REMARKS               PIC X(120).
           05  RATC-FILLER          PIC X(20).
