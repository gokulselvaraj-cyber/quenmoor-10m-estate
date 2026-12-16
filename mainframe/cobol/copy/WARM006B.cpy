      * ==================================================================
      * COPYBOOK : WARM006B - MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM006B.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(10).
           05  WARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARM-BROKER-REF            PIC X(14).
           05  WARM-UPDATED-TS            PIC X(26).
           05  WARM-CARGO-CLASS           PIC X(4).
           05  WARM-STATUS-CODE           PIC X(3).
           05  WARM-SETTLEMENT-DATE       PIC 9(8).
           05  WARM-SETTLEMENT-DATE-R REDEFINES WARM-SETTLEMENT-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-CURRENCY-CODE         PIC X(3).
           05  WARM-PERIL-CODE            PIC X(4).
           05  WARM-FILLER          PIC X(27).
