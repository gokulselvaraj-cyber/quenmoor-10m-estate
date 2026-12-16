      * ==================================================================
      * COPYBOOK : ACCM057Y - EMEA1MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM057Y.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(16).
           05  ACCM-BROKER-REF            PIC X(14).
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-COUNTRY-CODE          PIC X(2).
           05  ACCM-UPDATED-TS            PIC X(26).
           05  ACCM-CARGO-CLASS           PIC X(4).
           05  ACCM-PORT-OF-LOADING       PIC X(5).
           05  ACCM-VESSEL-NAME           PIC X(40).
           05  ACCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCM-FILLER          PIC X(38).
