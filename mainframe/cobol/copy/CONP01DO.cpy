      * ==================================================================
      * COPYBOOK : CONP01DO - APAC PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP01DO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-COUNTRY-CODE          PIC X(2).
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-CREATED-TS            PIC X(26).
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONP-LINE-COUNT            PIC S9(9) COMP.
           05  CONP-REMARKS               PIC X(120).
           05  CONP-UPDATED-TS            PIC X(26).
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-FILLER          PIC X(28).
