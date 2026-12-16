      * ==================================================================
      * COPYBOOK : COMR07VU - GULF1REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR07VU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(10).
           05  COMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMR-INSURED-NAME          PIC X(60).
           05  COMR-PERIL-CODE            PIC X(4).
           05  COMR-CARGO-CLASS           PIC X(4).
           05  COMR-APPROVED-FLAG         PIC X.
           05  COMR-FILLER          PIC X(34).
