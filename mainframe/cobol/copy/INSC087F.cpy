      * ==================================================================
      * COPYBOOK : INSC087F - GULF1CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC087F.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(12).
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-PORT-OF-LOADING       PIC X(5).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(19).
