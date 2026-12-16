      * ==================================================================
      * COPYBOOK : EXCH04Y3 - LEVANT HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH04Y3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-FILLER          PIC X(19).
