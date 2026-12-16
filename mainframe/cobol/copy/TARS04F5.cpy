      * ==================================================================
      * COPYBOOK : TARS04F5 - BALTIC STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS04F5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(10).
           05  TARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARS-COUNTRY-CODE          PIC X(2).
           05  TARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARS-INSURED-NAME          PIC X(60).
           05  TARS-VESSEL-NAME           PIC X(40).
           05  TARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARS-STATUS-CODE           PIC X(3).
           05  TARS-CURRENCY-CODE         PIC X(3).
           05  TARS-CREATED-BY            PIC X(12).
           05  TARS-QUANTITY              PIC S9(9) COMP.
           05  TARS-FILLER          PIC X(33).
