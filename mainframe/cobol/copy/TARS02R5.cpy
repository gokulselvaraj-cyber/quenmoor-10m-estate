      * ==================================================================
      * COPYBOOK : TARS02R5 - NORDIC STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS02R5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-CREATED-BY            PIC X(12).
           05  TARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARS-PORT-OF-LOADING       PIC X(5).
           05  TARS-CANCELLED-FLAG        PIC X.
           05  TARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARS-PERIL-CODE            PIC X(4).
           05  TARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARS-FILLER          PIC X(33).
