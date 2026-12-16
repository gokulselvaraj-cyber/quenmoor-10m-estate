      * ==================================================================
      * COPYBOOK : ROUR04AC - BALTIC REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR04AC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(12).
           05  ROUR-CURRENCY-CODE         PIC X(3).
           05  ROUR-CANCELLED-FLAG        PIC X.
           05  ROUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUR-EFFECTIVE-DATE        PIC 9(8).
           05  ROUR-EFFECTIVE-DATE-R REDEFINES ROUR-EFFECTIVE-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-STATUS-CODE           PIC X(3).
           05  ROUR-SETTLEMENT-DATE       PIC 9(8).
           05  ROUR-SETTLEMENT-DATE-R REDEFINES ROUR-SETTLEMENT-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUR-REMARKS               PIC X(120).
           05  ROUR-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUR-FILLER          PIC X(28).
