      * ==================================================================
      * COPYBOOK : CONP05WM - APAC1PROJECT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONP05WM.
           05  CONP-REC-TYPE        PIC X(2).
           05  CONP-CONTAINER-NO          PIC X(12).
           05  CONP-PROJECT-REF           PIC X(10).
           05  CONP-SURVEYOR-REF          PIC X(12).
           05  CONP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-EXPIRY-DATE           PIC 9(8).
           05  CONP-EXPIRY-DATE-R REDEFINES CONP-EXPIRY-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-CANCELLED-FLAG        PIC X.
           05  CONP-BROKER-REF            PIC X(14).
           05  CONP-PORT-OF-LOADING       PIC X(5).
           05  CONP-CURRENCY-CODE         PIC X(3).
           05  CONP-SETTLEMENT-DATE       PIC 9(8).
           05  CONP-SETTLEMENT-DATE-R REDEFINES CONP-SETTLEMENT-DATE.
               10  CONP-YYYY  PIC 9(4).
               10  CONP-MM    PIC 99.
               10  CONP-DD    PIC 99.
           05  CONP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONP-PERIL-CODE            PIC X(4).
           05  CONP-FILLER          PIC X(38).
