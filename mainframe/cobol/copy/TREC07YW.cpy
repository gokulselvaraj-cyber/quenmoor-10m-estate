      * ==================================================================
      * COPYBOOK : TREC07YW - GULF1CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC07YW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(10).
           05  TREC-SETTLEMENT-DATE       PIC 9(8).
           05  TREC-SETTLEMENT-DATE-R REDEFINES TREC-SETTLEMENT-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-QUANTITY              PIC S9(9) COMP.
           05  TREC-PRIORITY              PIC S9(9) COMP.
           05  TREC-VOYAGE-REF            PIC X(16).
           05  TREC-UPDATED-TS            PIC X(26).
           05  TREC-CREATED-TS            PIC X(26).
           05  TREC-STATUS-CODE           PIC X(3).
           05  TREC-INSURED-NAME          PIC X(60).
           05  TREC-FILLER          PIC X(24).
