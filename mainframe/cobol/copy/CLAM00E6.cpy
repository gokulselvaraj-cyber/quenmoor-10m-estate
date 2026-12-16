      * ==================================================================
      * COPYBOOK : CLAM00E6 - MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM00E6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(12).
           05  CLAM-PORT-OF-LOADING       PIC X(5).
           05  CLAM-CREATED-TS            PIC X(26).
           05  CLAM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-TREATY-REF            PIC X(12).
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
