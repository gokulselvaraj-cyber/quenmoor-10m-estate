      * ==================================================================
      * COPYBOOK : EXCH015D - APAC HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH015D.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-CREATED-TS            PIC X(26).
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(17).
