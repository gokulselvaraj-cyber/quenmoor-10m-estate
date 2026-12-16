      * ==================================================================
      * COPYBOOK : RATB0314 - IBERIA BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB0314.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(12).
           05  RATB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATB-PERIL-CODE            PIC X(4).
           05  RATB-CREATED-TS            PIC X(26).
           05  RATB-COUNTRY-CODE          PIC X(2).
           05  RATB-REMARKS               PIC X(120).
           05  RATB-PORT-OF-LOADING       PIC X(5).
           05  RATB-PORT-OF-DISCHARGE     PIC X(5).
           05  RATB-INSURED-NAME          PIC X(60).
           05  RATB-CREATED-BY            PIC X(12).
           05  RATB-FILLER          PIC X(32).
