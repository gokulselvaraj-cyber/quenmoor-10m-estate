      * ==================================================================
      * COPYBOOK : CLAF01VI - AMER FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF01VI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(12).
           05  CLAF-EFFECTIVE-DATE        PIC 9(8).
           05  CLAF-EFFECTIVE-DATE-R REDEFINES CLAF-EFFECTIVE-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-LIEN-FLAG             PIC X.
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAF-COUNTRY-CODE          PIC X(2).
           05  CLAF-VESSEL-NAME           PIC X(40).
           05  CLAF-REMARKS               PIC X(120).
           05  CLAF-FILLER          PIC X(22).
