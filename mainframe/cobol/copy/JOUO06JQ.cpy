      * ==================================================================
      * COPYBOOK : JOUO06JQ - AMER1OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO06JQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(12).
           05  JOUO-QUANTITY              PIC S9(9) COMP.
           05  JOUO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUO-SETTLEMENT-DATE       PIC 9(8).
           05  JOUO-SETTLEMENT-DATE-R REDEFINES JOUO-SETTLEMENT-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUO-TREATY-REF            PIC X(12).
           05  JOUO-REMARKS               PIC X(120).
           05  JOUO-UPDATED-TS            PIC X(26).
           05  JOUO-APPROVED-FLAG         PIC X.
           05  JOUO-CREATED-TS            PIC X(26).
           05  JOUO-INSURED-NAME          PIC X(60).
           05  JOUO-FILLER          PIC X(30).
