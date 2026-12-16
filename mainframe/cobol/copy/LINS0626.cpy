      * ==================================================================
      * COPYBOOK : LINS0626 - APAC1STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS0626.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(10).
           05  LINS-VOYAGE-REF            PIC X(16).
           05  LINS-COUNTRY-CODE          PIC X(2).
           05  LINS-PERIL-CODE            PIC X(4).
           05  LINS-APPROVED-FLAG         PIC X.
           05  LINS-CARGO-CLASS           PIC X(4).
           05  LINS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINS-SETTLEMENT-DATE       PIC 9(8).
           05  LINS-SETTLEMENT-DATE-R REDEFINES LINS-SETTLEMENT-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-UPDATED-TS            PIC X(26).
           05  LINS-FILLER          PIC X(22).
