      * ==================================================================
      * COPYBOOK : INSC06JF - AMER1CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC06JF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-PORT-OF-LOADING       PIC X(5).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-VESSEL-NAME           PIC X(40).
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-UPDATED-TS            PIC X(26).
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-FILLER          PIC X(19).
