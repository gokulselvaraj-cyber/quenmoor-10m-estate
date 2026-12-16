      * ==================================================================
      * COPYBOOK : RECM01AN - APAC MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM01AN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-PERIL-CODE            PIC X(4).
           05  RECM-BROKER-REF            PIC X(14).
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-SETTLEMENT-DATE       PIC 9(8).
           05  RECM-SETTLEMENT-DATE-R REDEFINES RECM-SETTLEMENT-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-TREATY-REF            PIC X(12).
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-CREATED-TS            PIC X(26).
           05  RECM-FILLER          PIC X(39).
