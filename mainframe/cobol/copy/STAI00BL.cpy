      * ==================================================================
      * COPYBOOK : STAI00BL - INLAND STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAI00BL.
           05  STAI-REC-TYPE        PIC X(2).
           05  STAI-STATEMENT-NO          PIC X(12).
           05  STAI-INLAND-REF            PIC X(10).
           05  STAI-UPDATED-TS            PIC X(26).
           05  STAI-CREATED-TS            PIC X(26).
           05  STAI-PORT-OF-DISCHARGE     PIC X(5).
           05  STAI-COUNTRY-CODE          PIC X(2).
           05  STAI-PORT-OF-LOADING       PIC X(5).
           05  STAI-CANCELLED-FLAG        PIC X.
           05  STAI-LIEN-FLAG             PIC X.
           05  STAI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAI-CARGO-CLASS           PIC X(4).
           05  STAI-SETTLEMENT-DATE       PIC 9(8).
           05  STAI-SETTLEMENT-DATE-R REDEFINES STAI-SETTLEMENT-DATE.
               10  STAI-YYYY  PIC 9(4).
               10  STAI-MM    PIC 99.
               10  STAI-DD    PIC 99.
           05  STAI-QUANTITY              PIC S9(9) COMP.
           05  STAI-FILLER          PIC X(25).
