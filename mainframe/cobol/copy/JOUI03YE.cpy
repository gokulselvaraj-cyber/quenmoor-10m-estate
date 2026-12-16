      * ==================================================================
      * COPYBOOK : JOUI03YE - BALTIC INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI03YE.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(12).
           05  JOUI-APPROVED-FLAG         PIC X.
           05  JOUI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUI-EXPIRY-DATE           PIC 9(8).
           05  JOUI-EXPIRY-DATE-R REDEFINES JOUI-EXPIRY-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-CARGO-CLASS           PIC X(4).
           05  JOUI-VESSEL-NAME           PIC X(40).
           05  JOUI-PERIL-CODE            PIC X(4).
           05  JOUI-CREATED-BY            PIC X(12).
           05  JOUI-CREATED-TS            PIC X(26).
           05  JOUI-CANCELLED-FLAG        PIC X.
           05  JOUI-UPDATED-TS            PIC X(26).
           05  JOUI-SETTLEMENT-DATE       PIC 9(8).
           05  JOUI-SETTLEMENT-DATE-R REDEFINES JOUI-SETTLEMENT-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-FILLER          PIC X(30).
