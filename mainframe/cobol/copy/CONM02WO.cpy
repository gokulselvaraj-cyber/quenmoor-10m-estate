      * ==================================================================
      * COPYBOOK : CONM02WO - IBERIA MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM02WO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(10).
           05  CONM-VOYAGE-REF            PIC X(16).
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-PRIORITY              PIC S9(9) COMP.
           05  CONM-FILLER          PIC X(16).
