      * ==================================================================
      * COPYBOOK : ROUR036C - IBERIA REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR036C.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(12).
           05  ROUR-UPDATED-TS            PIC X(26).
           05  ROUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUR-REMARKS               PIC X(120).
           05  ROUR-SETTLEMENT-DATE       PIC 9(8).
           05  ROUR-SETTLEMENT-DATE-R REDEFINES ROUR-SETTLEMENT-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-LINE-COUNT            PIC S9(9) COMP.
           05  ROUR-EXPIRY-DATE           PIC 9(8).
           05  ROUR-EXPIRY-DATE-R REDEFINES ROUR-EXPIRY-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-LIEN-FLAG             PIC X.
           05  ROUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUR-CURRENCY-CODE         PIC X(3).
           05  ROUR-CANCELLED-FLAG        PIC X.
           05  ROUR-PERIL-CODE            PIC X(4).
           05  ROUR-QUANTITY              PIC S9(9) COMP.
           05  ROUR-FILLER          PIC X(28).
