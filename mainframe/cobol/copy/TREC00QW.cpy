      * ==================================================================
      * COPYBOOK : TREC00QW - EMEA CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC00QW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(10).
           05  TREC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREC-PORT-OF-DISCHARGE     PIC X(5).
           05  TREC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREC-UPDATED-TS            PIC X(26).
           05  TREC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREC-PORT-OF-LOADING       PIC X(5).
           05  TREC-SURVEYOR-REF          PIC X(12).
           05  TREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREC-FILLER          PIC X(24).
