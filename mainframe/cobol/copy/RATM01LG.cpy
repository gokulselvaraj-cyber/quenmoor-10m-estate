      * ==================================================================
      * COPYBOOK : RATM01LG - APAC MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM01LG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(16).
           05  RATM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATM-COUNTRY-CODE          PIC X(2).
           05  RATM-UPDATED-TS            PIC X(26).
           05  RATM-CREATED-BY            PIC X(12).
           05  RATM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATM-LIEN-FLAG             PIC X.
           05  RATM-PERIL-CODE            PIC X(4).
           05  RATM-CREATED-TS            PIC X(26).
           05  RATM-VOYAGE-REF            PIC X(16).
           05  RATM-SETTLEMENT-DATE       PIC 9(8).
           05  RATM-SETTLEMENT-DATE-R REDEFINES RATM-SETTLEMENT-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-PORT-OF-LOADING       PIC X(5).
           05  RATM-INSURED-NAME          PIC X(60).
           05  RATM-FILLER          PIC X(20).
