      * ==================================================================
      * COPYBOOK : SETB04R3 - LEVANT BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB04R3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(10).
           05  SETB-CARGO-CLASS           PIC X(4).
           05  SETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETB-TREATY-REF            PIC X(12).
           05  SETB-CREATED-TS            PIC X(26).
           05  SETB-CURRENCY-CODE         PIC X(3).
           05  SETB-APPROVED-FLAG         PIC X.
           05  SETB-PERIL-CODE            PIC X(4).
           05  SETB-CANCELLED-FLAG        PIC X.
           05  SETB-VOYAGE-REF            PIC X(16).
           05  SETB-PORT-OF-LOADING       PIC X(5).
           05  SETB-FILLER          PIC X(31).
