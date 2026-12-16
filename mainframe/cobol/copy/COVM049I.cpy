      * ==================================================================
      * COPYBOOK : COVM049I - BALTIC MARINE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVM049I.
           05  COVM-REC-TYPE        PIC X(2).
           05  COVM-COVERAGE-NO           PIC X(12).
           05  COVM-MARINE-REF            PIC X(16).
           05  COVM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COVM-VESSEL-NAME           PIC X(40).
           05  COVM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVM-LIEN-FLAG             PIC X.
           05  COVM-REMARKS               PIC X(120).
           05  COVM-VOYAGE-REF            PIC X(16).
           05  COVM-PERIL-CODE            PIC X(4).
           05  COVM-COUNTRY-CODE          PIC X(2).
           05  COVM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVM-FILLER          PIC X(22).
