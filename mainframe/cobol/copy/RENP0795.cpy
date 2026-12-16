      * ==================================================================
      * COPYBOOK : RENP0795 - IBERIA1PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP0795.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(10).
           05  RENP-VOYAGE-REF            PIC X(16).
           05  RENP-PERIL-CODE            PIC X(4).
           05  RENP-CREATED-TS            PIC X(26).
           05  RENP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENP-CARGO-CLASS           PIC X(4).
           05  RENP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENP-BROKER-REF            PIC X(14).
           05  RENP-FILLER          PIC X(33).
