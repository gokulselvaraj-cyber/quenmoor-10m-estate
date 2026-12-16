      * ==================================================================
      * COPYBOOK : CONP00WM - EMEA PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP00WM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-CREATED-TS            PIC X(26).
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-CREATED-BY            PIC X(12).
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-FILLER          PIC X(38).
