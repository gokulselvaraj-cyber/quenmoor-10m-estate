      * ==================================================================
      * COPYBOOK : INST02Z3 - IBERIA TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST02Z3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INST-COUNTRY-CODE          PIC X(2).
           05  INST-CREATED-TS            PIC X(26).
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INST-UPDATED-TS            PIC X(26).
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(31).
