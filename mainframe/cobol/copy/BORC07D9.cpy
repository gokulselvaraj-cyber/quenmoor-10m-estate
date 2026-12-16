      * ==================================================================
      * COPYBOOK : BORC07D9 - IBERIA1CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC07D9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(10).
           05  BORC-TREATY-REF            PIC X(12).
           05  BORC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORC-CANCELLED-FLAG        PIC X.
           05  BORC-REMARKS               PIC X(120).
           05  BORC-UPDATED-TS            PIC X(26).
           05  BORC-EXPIRY-DATE           PIC 9(8).
           05  BORC-EXPIRY-DATE-R REDEFINES BORC-EXPIRY-DATE.
               10  BORC-YYYY  PIC 9(4).
               10  BORC-MM    PIC 99.
               10  BORC-DD    PIC 99.
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORC-FILLER          PIC X(37).
