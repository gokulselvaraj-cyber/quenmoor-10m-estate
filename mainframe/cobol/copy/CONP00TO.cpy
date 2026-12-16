      * ==================================================================
      * COPYBOOK : CONP00TO - EMEA PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP00TO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONP-CREATED-TS            PIC X(26).
           05  CONP-CARGO-CLASS           PIC X(4).
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-REMARKS               PIC X(120).
           05  CONP-STATUS-CODE           PIC X(3).
           05  CONP-FILLER          PIC X(28).
