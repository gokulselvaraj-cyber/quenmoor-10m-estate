      * ==================================================================
      * COPYBOOK : CONP081O - GULF1PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP081O.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(16).
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-PORT-OF-LOADING       PIC X(5).
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONP-CREATED-TS            PIC X(26).
           05  CONP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-REMARKS               PIC X(120).
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-COUNTRY-CODE          PIC X(2).
           05  CONP-FILLER          PIC X(28).
