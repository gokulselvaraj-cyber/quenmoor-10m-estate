      * ==================================================================
      * COPYBOOK : QUOT03KE - GULF TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT03KE.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(12).
           05  QUOT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOT-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOT-EFFECTIVE-DATE        PIC 9(8).
           05  QUOT-EFFECTIVE-DATE-R REDEFINES QUOT-EFFECTIVE-DATE.
               10  QUOT-YYYY  PIC 9(4).
               10  QUOT-MM    PIC 99.
               10  QUOT-DD    PIC 99.
           05  QUOT-CREATED-BY            PIC X(12).
           05  QUOT-CURRENCY-CODE         PIC X(3).
           05  QUOT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOT-PERIL-CODE            PIC X(4).
           05  QUOT-LIEN-FLAG             PIC X.
           05  QUOT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOT-QUANTITY              PIC S9(9) COMP.
           05  QUOT-CREATED-TS            PIC X(26).
           05  QUOT-FILLER          PIC X(30).
