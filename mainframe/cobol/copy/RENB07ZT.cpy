      * ==================================================================
      * COPYBOOK : RENB07ZT - GULF1BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB07ZT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(16).
           05  RENB-CARGO-CLASS           PIC X(4).
           05  RENB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENB-LINE-COUNT            PIC S9(9) COMP.
           05  RENB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENB-SURVEYOR-REF          PIC X(12).
           05  RENB-PERIL-CODE            PIC X(4).
           05  RENB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENB-CREATED-TS            PIC X(26).
           05  RENB-FILLER          PIC X(33).
