      * ==================================================================
      * COPYBOOK : JOUM014Q - APAC MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM014Q.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(10).
           05  JOUM-REMARKS               PIC X(120).
           05  JOUM-CARGO-CLASS           PIC X(4).
           05  JOUM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUM-CURRENCY-CODE         PIC X(3).
           05  JOUM-VOYAGE-REF            PIC X(16).
           05  JOUM-APPROVED-FLAG         PIC X.
           05  JOUM-SETTLEMENT-DATE       PIC 9(8).
           05  JOUM-SETTLEMENT-DATE-R REDEFINES JOUM-SETTLEMENT-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-CANCELLED-FLAG        PIC X.
           05  JOUM-PERIL-CODE            PIC X(4).
           05  JOUM-CREATED-TS            PIC X(26).
           05  JOUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUM-FILLER          PIC X(18).
