      * ==================================================================
      * COPYBOOK : CONM01BM - APAC MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM01BM.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-STATUS-CODE           PIC X(3).
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-UPDATED-TS            PIC X(26).
           05  CONM-VOYAGE-REF            PIC X(16).
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-EFFECTIVE-DATE        PIC 9(8).
           05  CONM-EFFECTIVE-DATE-R REDEFINES CONM-EFFECTIVE-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-SETTLEMENT-DATE       PIC 9(8).
           05  CONM-SETTLEMENT-DATE-R REDEFINES CONM-SETTLEMENT-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(26).
