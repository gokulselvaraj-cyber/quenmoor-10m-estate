      * ==================================================================
      * COPYBOOK : BORC05P9 - APAC1CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC05P9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(16).
           05  BORC-TREATY-REF            PIC X(12).
           05  BORC-EXPIRY-DATE           PIC 9(8).
           05  BORC-EXPIRY-DATE-R REDEFINES BORC-EXPIRY-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORC-INSURED-NAME          PIC X(60).
           05  BORC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORC-PERIL-CODE            PIC X(4).
           05  BORC-FILLER          PIC X(37).
