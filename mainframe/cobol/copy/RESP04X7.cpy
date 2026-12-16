      * ==================================================================
      * COPYBOOK : RESP04X7 - LEVANT PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP04X7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(12).
           05  RESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESP-PERIL-CODE            PIC X(4).
           05  RESP-CARGO-CLASS           PIC X(4).
           05  RESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-REMARKS               PIC X(120).
           05  RESP-VOYAGE-REF            PIC X(16).
           05  RESP-FILLER          PIC X(35).
