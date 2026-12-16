      * ==================================================================
      * COPYBOOK : CONP059O - EMEA1PROJECT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP059O.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONDITION-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(10).
           05  CONP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONP-CARGO-CLASS           PIC X(4).
           05  CONP-INSURED-NAME          PIC X(60).
           05  CONP-CREATED-TS            PIC X(26).
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-APPROVED-FLAG         PIC X.
           05  CONP-COUNTRY-CODE          PIC X(2).
           05  CONP-VESSEL-NAME           PIC X(40).
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-FILLER          PIC X(28).
