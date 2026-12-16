      * ==================================================================
      * COPYBOOK : CURM03V3 - GULF MARINE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURM03V3.
           05  CURM-REC-TYPE        PIC X(2).
           05  CURM-CURRENCY-NO           PIC X(12).
           05  CURM-MARINE-REF            PIC X(10).
           05  CURM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURM-CARGO-CLASS           PIC X(4).
           05  CURM-VOYAGE-REF            PIC X(16).
           05  CURM-PERIL-CODE            PIC X(4).
           05  CURM-CANCELLED-FLAG        PIC X.
           05  CURM-CREATED-TS            PIC X(26).
           05  CURM-STATUS-CODE           PIC X(3).
           05  CURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURM-COUNTRY-CODE          PIC X(2).
           05  CURM-PORT-OF-DISCHARGE     PIC X(5).
           05  CURM-FILLER          PIC X(31).
