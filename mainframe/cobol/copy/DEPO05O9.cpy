      * ==================================================================
      * COPYBOOK : DEPO05O9 - APAC1OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO05O9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-REMARKS               PIC X(120).
           05  DEPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPO-TREATY-REF            PIC X(12).
           05  DEPO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPO-PRIORITY              PIC S9(9) COMP.
           05  DEPO-INSURED-NAME          PIC X(60).
           05  DEPO-PERIL-CODE            PIC X(4).
           05  DEPO-APPROVED-FLAG         PIC X.
           05  DEPO-QUANTITY              PIC S9(9) COMP.
           05  DEPO-LIEN-FLAG             PIC X.
           05  DEPO-SETTLEMENT-DATE       PIC 9(8).
           05  DEPO-SETTLEMENT-DATE-R REDEFINES DEPO-SETTLEMENT-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-FILLER          PIC X(25).
