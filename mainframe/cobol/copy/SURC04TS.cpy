      * ==================================================================
      * COPYBOOK : SURC04TS - LEVANT CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC04TS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(12).
           05  SURC-PERIL-CODE            PIC X(4).
           05  SURC-CARGO-CLASS           PIC X(4).
           05  SURC-STATUS-CODE           PIC X(3).
           05  SURC-UPDATED-TS            PIC X(26).
           05  SURC-CANCELLED-FLAG        PIC X.
           05  SURC-PRIORITY              PIC S9(9) COMP.
           05  SURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-QUANTITY              PIC S9(9) COMP.
           05  SURC-VESSEL-NAME           PIC X(40).
           05  SURC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURC-FILLER          PIC X(32).
