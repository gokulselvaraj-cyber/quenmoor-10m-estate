      * ==================================================================
      * COPYBOOK : ACCP084Y - GULF1PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP084Y.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(10).
           05  ACCP-CURRENCY-CODE         PIC X(3).
           05  ACCP-TREATY-REF            PIC X(12).
           05  ACCP-BROKER-REF            PIC X(14).
           05  ACCP-QUANTITY              PIC S9(9) COMP.
           05  ACCP-CANCELLED-FLAG        PIC X.
           05  ACCP-CARGO-CLASS           PIC X(4).
           05  ACCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCP-CREATED-TS            PIC X(26).
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-FILLER          PIC X(26).
