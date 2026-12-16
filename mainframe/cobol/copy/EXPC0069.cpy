      * ==================================================================
      * COPYBOOK : EXPC0069 - CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC0069.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(12).
           05  EXPC-CONTACT-EMAIL         PIC X(80).
           05  EXPC-PERIL-CODE            PIC X(4).
           05  EXPC-SETTLEMENT-DATE       PIC 9(8).
           05  EXPC-SETTLEMENT-DATE-R REDEFINES EXPC-SETTLEMENT-DATE.
               10  EXPC-YYYY  PIC 9(4).
               10  EXPC-MM    PIC 99.
               10  EXPC-DD    PIC 99.
           05  EXPC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-EXPIRY-DATE           PIC 9(8).
           05  EXPC-EXPIRY-DATE-R REDEFINES EXPC-EXPIRY-DATE.
               10  EXPC-YYYY  PIC 9(4).
               10  EXPC-MM    PIC 99.
               10  EXPC-DD    PIC 99.
           05  EXPC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPC-REMARKS               PIC X(120).
           05  EXPC-TREATY-REF            PIC X(12).
           05  EXPC-FILLER          PIC X(25).
