      * ==================================================================
      * COPYBOOK : CONM02CO - NORDIC MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM02CO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-SETTLEMENT-DATE       PIC 9(8).
           05  CONM-SETTLEMENT-DATE-R REDEFINES CONM-SETTLEMENT-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-VESSEL-NAME           PIC X(40).
           05  CONM-CREATED-TS            PIC X(26).
           05  CONM-PORT-OF-DISCHARGE     PIC X(5).
           05  CONM-EXPIRY-DATE           PIC 9(8).
           05  CONM-EXPIRY-DATE-R REDEFINES CONM-EXPIRY-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-CREATED-BY            PIC X(12).
           05  CONM-FILLER          PIC X(16).
