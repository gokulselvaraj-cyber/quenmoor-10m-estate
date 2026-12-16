      * ==================================================================
      * COPYBOOK : CONI059A - EMEA1INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI059A.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(12).
           05  CONI-BROKER-REF            PIC X(14).
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-UPDATED-TS            PIC X(26).
           05  CONI-INSURED-NAME          PIC X(60).
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-CREATED-BY            PIC X(12).
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-FILLER          PIC X(38).
