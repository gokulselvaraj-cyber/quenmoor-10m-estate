      * ==================================================================
      * COPYBOOK : INSC05FF - EMEA1CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC05FF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-LINE-COUNT            PIC S9(9) COMP.
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-TREATY-REF            PIC X(12).
           05  INSC-FILLER          PIC X(19).
