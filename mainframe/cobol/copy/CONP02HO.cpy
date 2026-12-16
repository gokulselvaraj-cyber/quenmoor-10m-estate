      * ==================================================================
      * COPYBOOK : CONP02HO - NORDIC PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP02HO.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-PRIORITY              PIC S9(9) COMP.
           05  CONP-CREATED-BY            PIC X(12).
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-COUNTRY-CODE          PIC X(2).
           05  CONP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONP-TREATY-REF            PIC X(12).
           05  CONP-VOYAGE-REF            PIC X(16).
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-FILLER          PIC X(28).
