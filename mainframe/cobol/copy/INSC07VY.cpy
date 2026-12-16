      * ==================================================================
      * COPYBOOK : INSC07VY - GULF1CARGO INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC07VY.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSPECTION-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-FILLER          PIC X(38).
