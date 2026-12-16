      * ==================================================================
      * COPYBOOK : BORC04L9 - LEVANT CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC04L9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(12).
           05  BORC-CREATED-BY            PIC X(12).
           05  BORC-PORT-OF-DISCHARGE     PIC X(5).
           05  BORC-CURRENCY-CODE         PIC X(3).
           05  BORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORC-CREATED-TS            PIC X(26).
           05  BORC-REMARKS               PIC X(120).
           05  BORC-INSURED-NAME          PIC X(60).
           05  BORC-SURVEYOR-REF          PIC X(12).
           05  BORC-FILLER          PIC X(37).
