      * ==================================================================
      * COPYBOOK : CARO055W - EMEA1OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO055W.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(10).
           05  CARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARO-APPROVED-FLAG         PIC X.
           05  CARO-COUNTRY-CODE          PIC X(2).
           05  CARO-SETTLEMENT-DATE       PIC 9(8).
           05  CARO-SETTLEMENT-DATE-R REDEFINES CARO-SETTLEMENT-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARO-CANCELLED-FLAG        PIC X.
           05  CARO-EXPIRY-DATE           PIC 9(8).
           05  CARO-EXPIRY-DATE-R REDEFINES CARO-EXPIRY-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-STATUS-CODE           PIC X(3).
           05  CARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-LINE-COUNT            PIC S9(9) COMP.
           05  CARO-PORT-OF-DISCHARGE     PIC X(5).
           05  CARO-LIEN-FLAG             PIC X.
           05  CARO-FILLER          PIC X(36).
