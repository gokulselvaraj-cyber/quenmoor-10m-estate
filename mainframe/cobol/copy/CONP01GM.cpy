      * ==================================================================
      * COPYBOOK : CONP01GM - APAC PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP01GM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(12).
           05  CONP-LINE-COUNT            PIC S9(9) COMP.
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-EFFECTIVE-DATE        PIC 9(8).
           05  CONP-EFFECTIVE-DATE-R REDEFINES CONP-EFFECTIVE-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-CREATED-BY            PIC X(12).
           05  CONP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-FILLER          PIC X(38).
