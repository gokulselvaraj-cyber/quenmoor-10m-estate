      * ==================================================================
      * COPYBOOK : TREC02EW - NORDIC CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC02EW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(12).
           05  TREC-PORT-OF-LOADING       PIC X(5).
           05  TREC-UPDATED-TS            PIC X(26).
           05  TREC-TREATY-REF            PIC X(12).
           05  TREC-SETTLEMENT-DATE       PIC 9(8).
           05  TREC-SETTLEMENT-DATE-R REDEFINES TREC-SETTLEMENT-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREC-PORT-OF-DISCHARGE     PIC X(5).
           05  TREC-CREATED-TS            PIC X(26).
           05  TREC-APPROVED-FLAG         PIC X.
           05  TREC-FILLER          PIC X(24).
