      * ==================================================================
      * COPYBOOK : DEDT0787 - IBERIA1TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT0787.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(10).
           05  DEDT-CREATED-TS            PIC X(26).
           05  DEDT-CARGO-CLASS           PIC X(4).
           05  DEDT-INSURED-NAME          PIC X(60).
           05  DEDT-PERIL-CODE            PIC X(4).
           05  DEDT-CREATED-BY            PIC X(12).
           05  DEDT-TREATY-REF            PIC X(12).
           05  DEDT-PORT-OF-LOADING       PIC X(5).
           05  DEDT-EFFECTIVE-DATE        PIC 9(8).
           05  DEDT-EFFECTIVE-DATE-R REDEFINES DEDT-EFFECTIVE-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDT-SETTLEMENT-DATE       PIC 9(8).
           05  DEDT-SETTLEMENT-DATE-R REDEFINES DEDT-SETTLEMENT-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-REMARKS               PIC X(120).
           05  DEDT-FILLER          PIC X(23).
