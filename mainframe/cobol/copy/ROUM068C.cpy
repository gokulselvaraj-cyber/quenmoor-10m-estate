      * ==================================================================
      * COPYBOOK : ROUM068C - AMER1MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM068C.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(10).
           05  ROUM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUM-PRIORITY              PIC S9(9) COMP.
           05  ROUM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUM-LIEN-FLAG             PIC X.
           05  ROUM-VOYAGE-REF            PIC X(16).
           05  ROUM-EXPIRY-DATE           PIC 9(8).
           05  ROUM-EXPIRY-DATE-R REDEFINES ROUM-EXPIRY-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUM-SETTLEMENT-DATE       PIC 9(8).
           05  ROUM-SETTLEMENT-DATE-R REDEFINES ROUM-SETTLEMENT-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-UPDATED-TS            PIC X(26).
           05  ROUM-EFFECTIVE-DATE        PIC 9(8).
           05  ROUM-EFFECTIVE-DATE-R REDEFINES ROUM-EFFECTIVE-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-REMARKS               PIC X(120).
           05  ROUM-FILLER          PIC X(28).
