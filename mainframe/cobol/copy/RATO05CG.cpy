      * ==================================================================
      * COPYBOOK : RATO05CG - EMEA1OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO05CG.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(10).
           05  RATO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATO-VOYAGE-REF            PIC X(16).
           05  RATO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATO-CARGO-CLASS           PIC X(4).
           05  RATO-STATUS-CODE           PIC X(3).
           05  RATO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATO-EXPIRY-DATE           PIC 9(8).
           05  RATO-EXPIRY-DATE-R REDEFINES RATO-EXPIRY-DATE.
               10  RATO-YYYY  PIC 9(4).
               10  RATO-MM    PIC 99.
               10  RATO-DD    PIC 99.
           05  RATO-LIEN-FLAG             PIC X.
           05  RATO-PORT-OF-DISCHARGE     PIC X(5).
           05  RATO-FILLER          PIC X(32).
