      * ==================================================================
      * COPYBOOK : CLAM02M6 - NORDIC MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM02M6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-VESSEL-NAME           PIC X(40).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
