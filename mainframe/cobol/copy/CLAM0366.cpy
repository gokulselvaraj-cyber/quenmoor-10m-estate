      * ==================================================================
      * COPYBOOK : CLAM0366 - IBERIA MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM0366.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-COUNTRY-CODE          PIC X(2).
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
