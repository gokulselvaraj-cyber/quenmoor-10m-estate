      * ==================================================================
      * COPYBOOK : TREC006W - CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC006W.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(10).
           05  TREC-CREATED-TS            PIC X(26).
           05  TREC-EFFECTIVE-DATE        PIC 9(8).
           05  TREC-EFFECTIVE-DATE-R REDEFINES TREC-EFFECTIVE-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-VOYAGE-REF            PIC X(16).
           05  TREC-CURRENCY-CODE         PIC X(3).
           05  TREC-UPDATED-TS            PIC X(26).
           05  TREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREC-FILLER          PIC X(24).
