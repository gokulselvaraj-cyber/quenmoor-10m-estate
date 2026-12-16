      * ==================================================================
      * COPYBOOK : TREC042W - BALTIC CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC042W.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(16).
           05  TREC-CURRENCY-CODE         PIC X(3).
           05  TREC-VOYAGE-REF            PIC X(16).
           05  TREC-STATUS-CODE           PIC X(3).
           05  TREC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREC-INSURED-NAME          PIC X(60).
           05  TREC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREC-EFFECTIVE-DATE        PIC 9(8).
           05  TREC-EFFECTIVE-DATE-R REDEFINES TREC-EFFECTIVE-DATE.
               10  TREC-YYYY  PIC 9(4).
               10  TREC-MM    PIC 99.
               10  TREC-DD    PIC 99.
           05  TREC-SURVEYOR-REF          PIC X(12).
           05  TREC-BROKER-REF            PIC X(14).
           05  TREC-FILLER          PIC X(24).
