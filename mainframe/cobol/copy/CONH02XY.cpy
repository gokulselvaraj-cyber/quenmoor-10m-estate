      * ==================================================================
      * COPYBOOK : CONH02XY - IBERIA HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH02XY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-COUNTRY-CODE          PIC X(2).
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-INSURED-NAME          PIC X(60).
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-CREATED-TS            PIC X(26).
           05  CONH-FILLER          PIC X(38).
