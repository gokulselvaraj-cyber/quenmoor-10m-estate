      * ==================================================================
      * COPYBOOK : RENB01BT - APAC BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB01BT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(12).
           05  RENB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENB-TREATY-REF            PIC X(12).
           05  RENB-PERIL-CODE            PIC X(4).
           05  RENB-INSURED-NAME          PIC X(60).
           05  RENB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENB-REMARKS               PIC X(120).
           05  RENB-CARGO-CLASS           PIC X(4).
           05  RENB-FILLER          PIC X(33).
