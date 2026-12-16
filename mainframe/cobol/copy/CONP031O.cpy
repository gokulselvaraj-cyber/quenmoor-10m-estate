      * ==================================================================
      * COPYBOOK : CONP031O - IBERIA PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP031O.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONP-CURRENCY-CODE         PIC X(3).
           05  CONP-EFFECTIVE-DATE        PIC 9(8).
           05  CONP-EFFECTIVE-DATE-R REDEFINES CONP-EFFECTIVE-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-TREATY-REF            PIC X(12).
           05  CONP-SETTLEMENT-DATE       PIC 9(8).
           05  CONP-SETTLEMENT-DATE-R REDEFINES CONP-SETTLEMENT-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-FILLER          PIC X(28).
