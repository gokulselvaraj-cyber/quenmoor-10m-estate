      * ==================================================================
      * COPYBOOK : ACCH00QA - EMEA HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH00QA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(10).
           05  ACCH-CREATED-TS            PIC X(26).
           05  ACCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCH-CREATED-BY            PIC X(12).
           05  ACCH-UPDATED-TS            PIC X(26).
           05  ACCH-CARGO-CLASS           PIC X(4).
           05  ACCH-COUNTRY-CODE          PIC X(2).
           05  ACCH-PORT-OF-LOADING       PIC X(5).
           05  ACCH-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCH-FILLER          PIC X(26).
