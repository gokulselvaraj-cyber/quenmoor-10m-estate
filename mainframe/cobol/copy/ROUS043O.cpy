      * ==================================================================
      * COPYBOOK : ROUS043O - BALTIC STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS043O.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(16).
           05  ROUS-REMARKS               PIC X(120).
           05  ROUS-COUNTRY-CODE          PIC X(2).
           05  ROUS-SURVEYOR-REF          PIC X(12).
           05  ROUS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUS-CREATED-TS            PIC X(26).
           05  ROUS-TREATY-REF            PIC X(12).
           05  ROUS-CURRENCY-CODE         PIC X(3).
           05  ROUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUS-QUANTITY              PIC S9(9) COMP.
           05  ROUS-CREATED-BY            PIC X(12).
           05  ROUS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUS-LIEN-FLAG             PIC X.
           05  ROUS-FILLER          PIC X(28).
