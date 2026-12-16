      * ==================================================================
      * COPYBOOK : ALLH01AM - APAC HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH01AM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(16).
           05  ALLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-CARGO-CLASS           PIC X(4).
           05  ALLH-CREATED-TS            PIC X(26).
           05  ALLH-CANCELLED-FLAG        PIC X.
           05  ALLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLH-QUANTITY              PIC S9(9) COMP.
           05  ALLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-FILLER          PIC X(38).
