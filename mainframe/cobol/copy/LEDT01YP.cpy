      * ==================================================================
      * COPYBOOK : LEDT01YP - AMER TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT01YP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(12).
           05  LEDT-LINE-COUNT            PIC S9(9) COMP.
           05  LEDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDT-PRIORITY              PIC S9(9) COMP.
           05  LEDT-COUNTRY-CODE          PIC X(2).
           05  LEDT-APPROVED-FLAG         PIC X.
           05  LEDT-VOYAGE-REF            PIC X(16).
           05  LEDT-PERIL-CODE            PIC X(4).
           05  LEDT-CREATED-BY            PIC X(12).
           05  LEDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDT-FILLER          PIC X(17).
