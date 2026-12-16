      * ==================================================================
      * COPYBOOK : ENDB01AT - APAC BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB01AT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(16).
           05  ENDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDB-CARGO-CLASS           PIC X(4).
           05  ENDB-REMARKS               PIC X(120).
           05  ENDB-VESSEL-NAME           PIC X(40).
           05  ENDB-CANCELLED-FLAG        PIC X.
           05  ENDB-COUNTRY-CODE          PIC X(2).
           05  ENDB-PERIL-CODE            PIC X(4).
           05  ENDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDB-FILLER          PIC X(21).
