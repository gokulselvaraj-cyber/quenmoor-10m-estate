      * ==================================================================
      * COPYBOOK : CONP03LO - GULF PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP03LO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-REMARKS               PIC X(120).
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-EFFECTIVE-DATE        PIC 9(8).
           05  CONP-EFFECTIVE-DATE-R REDEFINES CONP-EFFECTIVE-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONP-UPDATED-TS            PIC X(26).
           05  CONP-SETTLEMENT-DATE       PIC 9(8).
           05  CONP-SETTLEMENT-DATE-R REDEFINES CONP-SETTLEMENT-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-FILLER          PIC X(28).
