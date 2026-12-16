      * ==================================================================
      * COPYBOOK : CONP01XO - AMER PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP01XO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-LIEN-FLAG             PIC X.
           05  CONP-UPDATED-TS            PIC X(26).
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-CURRENCY-CODE         PIC X(3).
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-PORT-OF-LOADING       PIC X(5).
           05  CONP-REMARKS               PIC X(120).
           05  CONP-FILLER          PIC X(28).
