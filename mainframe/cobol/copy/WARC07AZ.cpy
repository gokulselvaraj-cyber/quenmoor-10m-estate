      * ==================================================================
      * COPYBOOK : WARC07AZ - IBERIA1CARGO WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARC07AZ.
           05  WARC-REC-TYPE        PIC X(2).
           05  WARC-WARRANTY-NO           PIC X(12).
           05  WARC-CARGO-REF             PIC X(12).
           05  WARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARC-SETTLEMENT-DATE       PIC 9(8).
           05  WARC-SETTLEMENT-DATE-R REDEFINES WARC-SETTLEMENT-DATE.
               10  WARC-YYYY  PIC 9(4).
               10  WARC-MM    PIC 99.
               10  WARC-DD    PIC 99.
           05  WARC-UPDATED-TS            PIC X(26).
           05  WARC-EFFECTIVE-DATE        PIC 9(8).
           05  WARC-EFFECTIVE-DATE-R REDEFINES WARC-EFFECTIVE-DATE.
               10  WARC-YYYY  PIC 9(4).
               10  WARC-MM    PIC 99.
               10  WARC-DD    PIC 99.
           05  WARC-VESSEL-NAME           PIC X(40).
           05  WARC-QUANTITY              PIC S9(9) COMP.
           05  WARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARC-APPROVED-FLAG         PIC X.
           05  WARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARC-STATUS-CODE           PIC X(3).
           05  WARC-INSURED-NAME          PIC X(60).
           05  WARC-BROKER-REF            PIC X(14).
           05  WARC-FILLER          PIC X(27).
