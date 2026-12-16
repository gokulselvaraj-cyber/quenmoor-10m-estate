      * ==================================================================
      * COPYBOOK : CONP04PO - LEVANT PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP04PO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONP-TREATY-REF            PIC X(12).
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-QUANTITY              PIC S9(9) COMP.
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-FILLER          PIC X(28).
