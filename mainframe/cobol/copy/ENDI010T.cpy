      * ==================================================================
      * COPYBOOK : ENDI010T - EMEA INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI010T.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(12).
           05  ENDI-EXPIRY-DATE           PIC 9(8).
           05  ENDI-EXPIRY-DATE-R REDEFINES ENDI-EXPIRY-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-CREATED-TS            PIC X(26).
           05  ENDI-SETTLEMENT-DATE       PIC 9(8).
           05  ENDI-SETTLEMENT-DATE-R REDEFINES ENDI-SETTLEMENT-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-VOYAGE-REF            PIC X(16).
           05  ENDI-APPROVED-FLAG         PIC X.
           05  ENDI-CARGO-CLASS           PIC X(4).
           05  ENDI-INSURED-NAME          PIC X(60).
           05  ENDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDI-CANCELLED-FLAG        PIC X.
           05  ENDI-FILLER          PIC X(21).
