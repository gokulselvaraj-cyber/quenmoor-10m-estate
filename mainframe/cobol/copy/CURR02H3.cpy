      * ==================================================================
      * COPYBOOK : CURR02H3 - NORDIC REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR02H3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(12).
           05  CURR-VESSEL-NAME           PIC X(40).
           05  CURR-PERIL-CODE            PIC X(4).
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-PORT-OF-DISCHARGE     PIC X(5).
           05  CURR-REMARKS               PIC X(120).
           05  CURR-EFFECTIVE-DATE        PIC 9(8).
           05  CURR-EFFECTIVE-DATE-R REDEFINES CURR-EFFECTIVE-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-CREATED-TS            PIC X(26).
           05  CURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURR-INSURED-NAME          PIC X(60).
           05  CURR-CREATED-BY            PIC X(12).
           05  CURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURR-FILLER          PIC X(31).
