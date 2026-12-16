      * ==================================================================
      * COPYBOOK : COMR02VU - IBERIA REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR02VU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(16).
           05  COMR-CREATED-BY            PIC X(12).
           05  COMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMR-PERIL-CODE            PIC X(4).
           05  COMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMR-LINE-COUNT            PIC S9(9) COMP.
           05  COMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMR-CARGO-CLASS           PIC X(4).
           05  COMR-FILLER          PIC X(34).
