      * ==================================================================
      * COPYBOOK : TREC06AW - AMER1CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC06AW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(16).
           05  TREC-COUNTRY-CODE          PIC X(2).
           05  TREC-PERIL-CODE            PIC X(4).
           05  TREC-INSURED-NAME          PIC X(60).
           05  TREC-CREATED-TS            PIC X(26).
           05  TREC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREC-APPROVED-FLAG         PIC X.
           05  TREC-BROKER-REF            PIC X(14).
           05  TREC-PORT-OF-LOADING       PIC X(5).
           05  TREC-FILLER          PIC X(24).
