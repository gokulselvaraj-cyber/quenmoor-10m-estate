      * ==================================================================
      * COPYBOOK : CARR064W - AMER1REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR064W.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(10).
           05  CARR-PORT-OF-LOADING       PIC X(5).
           05  CARR-EXPIRY-DATE           PIC 9(8).
           05  CARR-EXPIRY-DATE-R REDEFINES CARR-EXPIRY-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARR-SETTLEMENT-DATE       PIC 9(8).
           05  CARR-SETTLEMENT-DATE-R REDEFINES CARR-SETTLEMENT-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-REMARKS               PIC X(120).
           05  CARR-LIEN-FLAG             PIC X.
           05  CARR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARR-FILLER          PIC X(24).
