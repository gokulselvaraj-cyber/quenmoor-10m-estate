      * ==================================================================
      * COPYBOOK : CLAF057I - EMEA1FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF057I.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-VESSEL-NAME           PIC X(40).
           05  CLAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAF-CREATED-TS            PIC X(26).
           05  CLAF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-QUANTITY              PIC S9(9) COMP.
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-CREATED-BY            PIC X(12).
           05  CLAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAF-TREATY-REF            PIC X(12).
           05  CLAF-PERIL-CODE            PIC X(4).
           05  CLAF-FILLER          PIC X(22).
