      * ==================================================================
      * COPYBOOK : CLAM05Y6 - APAC1MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM05Y6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
