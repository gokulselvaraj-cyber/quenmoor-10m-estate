      * ==================================================================
      * COPYBOOK : TREC01UW - AMER CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC01UW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(16).
           05  TREC-VOYAGE-REF            PIC X(16).
           05  TREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREC-QUANTITY              PIC S9(9) COMP.
           05  TREC-REMARKS               PIC X(120).
           05  TREC-EXPIRY-DATE           PIC 9(8).
           05  TREC-EXPIRY-DATE-R REDEFINES TREC-EXPIRY-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-CANCELLED-FLAG        PIC X.
           05  TREC-VESSEL-NAME           PIC X(40).
           05  TREC-CONTACT-EMAIL         PIC X(80).
           05  TREC-FILLER          PIC X(24).
