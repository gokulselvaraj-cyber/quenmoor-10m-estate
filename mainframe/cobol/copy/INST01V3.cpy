      * ==================================================================
      * COPYBOOK : INST01V3 - AMER TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST01V3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-CREATED-BY            PIC X(12).
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-REMARKS               PIC X(120).
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-LIEN-FLAG             PIC X.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-CREATED-TS            PIC X(26).
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(31).
