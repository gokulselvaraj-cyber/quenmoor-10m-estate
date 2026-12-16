      * ==================================================================
      * COPYBOOK : TARP064T - AMER1PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP064T.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(16).
           05  TARP-VESSEL-NAME           PIC X(40).
           05  TARP-QUANTITY              PIC S9(9) COMP.
           05  TARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARP-COUNTRY-CODE          PIC X(2).
           05  TARP-REMARKS               PIC X(120).
           05  TARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARP-CREATED-BY            PIC X(12).
           05  TARP-FILLER          PIC X(21).
