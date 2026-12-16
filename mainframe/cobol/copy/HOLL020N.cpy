      * ==================================================================
      * COPYBOOK : HOLL020N - AMER LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL020N.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(10).
           05  HOLL-COUNTRY-CODE          PIC X(2).
           05  HOLL-APPROVED-FLAG         PIC X.
           05  HOLL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLL-CARGO-CLASS           PIC X(4).
           05  HOLL-VESSEL-NAME           PIC X(40).
           05  HOLL-REMARKS               PIC X(120).
           05  HOLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLL-FILLER          PIC X(39).
