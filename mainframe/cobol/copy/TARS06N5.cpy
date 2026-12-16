      * ==================================================================
      * COPYBOOK : TARS06N5 - AMER1STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS06N5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(10).
           05  TARS-CURRENCY-CODE         PIC X(3).
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-REMARKS               PIC X(120).
           05  TARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARS-INSURED-NAME          PIC X(60).
           05  TARS-COUNTRY-CODE          PIC X(2).
           05  TARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARS-LIEN-FLAG             PIC X.
           05  TARS-FILLER          PIC X(33).
