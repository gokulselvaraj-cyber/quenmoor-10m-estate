      * ==================================================================
      * COPYBOOK : CARC01BK - APAC CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC01BK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(10).
           05  CARC-CREATED-TS            PIC X(26).
           05  CARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARC-UPDATED-TS            PIC X(26).
           05  CARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARC-PERIL-CODE            PIC X(4).
           05  CARC-TREATY-REF            PIC X(12).
           05  CARC-BROKER-REF            PIC X(14).
           05  CARC-CURRENCY-CODE         PIC X(3).
           05  CARC-CARGO-CLASS           PIC X(4).
           05  CARC-CREATED-BY            PIC X(12).
           05  CARC-PORT-OF-DISCHARGE     PIC X(5).
           05  CARC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARC-FILLER          PIC X(24).
