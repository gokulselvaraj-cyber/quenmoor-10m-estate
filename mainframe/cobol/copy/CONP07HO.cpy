      * ==================================================================
      * COPYBOOK : CONP07HO - IBERIA1PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP07HO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(16).
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-CREATED-TS            PIC X(26).
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-CURRENCY-CODE         PIC X(3).
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-FILLER          PIC X(28).
