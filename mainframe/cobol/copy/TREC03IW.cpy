      * ==================================================================
      * COPYBOOK : TREC03IW - GULF CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC03IW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(16).
           05  TREC-EXPIRY-DATE           PIC 9(8).
           05  TREC-EXPIRY-DATE-R REDEFINES TREC-EXPIRY-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-CANCELLED-FLAG        PIC X.
           05  TREC-PORT-OF-DISCHARGE     PIC X(5).
           05  TREC-SETTLEMENT-DATE       PIC 9(8).
           05  TREC-SETTLEMENT-DATE-R REDEFINES TREC-SETTLEMENT-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-APPROVED-FLAG         PIC X.
           05  TREC-CARGO-CLASS           PIC X(4).
           05  TREC-EFFECTIVE-DATE        PIC 9(8).
           05  TREC-EFFECTIVE-DATE-R REDEFINES TREC-EFFECTIVE-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREC-FILLER          PIC X(24).
