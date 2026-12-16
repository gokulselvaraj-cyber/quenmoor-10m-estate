      * ==================================================================
      * COPYBOOK : CLAF01BI - APAC FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF01BI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(12).
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-LINE-COUNT            PIC S9(9) COMP.
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAF-COUNTRY-CODE          PIC X(2).
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-INSURED-NAME          PIC X(60).
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-FILLER          PIC X(22).
