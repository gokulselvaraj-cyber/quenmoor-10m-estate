      * ==================================================================
      * COPYBOOK : TREC05QW - APAC1CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC05QW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(12).
           05  TREC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREC-LIEN-FLAG             PIC X.
           05  TREC-CREATED-TS            PIC X(26).
           05  TREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREC-EFFECTIVE-DATE        PIC 9(8).
           05  TREC-EFFECTIVE-DATE-R REDEFINES TREC-EFFECTIVE-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREC-CARGO-CLASS           PIC X(4).
           05  TREC-FILLER          PIC X(24).
