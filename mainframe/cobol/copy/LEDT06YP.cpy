      * ==================================================================
      * COPYBOOK : LEDT06YP - NORDIC1TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT06YP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(12).
           05  LEDT-EFFECTIVE-DATE        PIC 9(8).
           05  LEDT-EFFECTIVE-DATE-R REDEFINES LEDT-EFFECTIVE-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-CURRENCY-CODE         PIC X(3).
           05  LEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDT-INSURED-NAME          PIC X(60).
           05  LEDT-PERIL-CODE            PIC X(4).
           05  LEDT-SETTLEMENT-DATE       PIC 9(8).
           05  LEDT-SETTLEMENT-DATE-R REDEFINES LEDT-SETTLEMENT-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-STATUS-CODE           PIC X(3).
           05  LEDT-QUANTITY              PIC S9(9) COMP.
           05  LEDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDT-TREATY-REF            PIC X(12).
           05  LEDT-FILLER          PIC X(17).
