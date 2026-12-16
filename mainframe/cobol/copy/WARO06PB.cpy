      * ==================================================================
      * COPYBOOK : WARO06PB - NORDIC1OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO06PB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(16).
           05  WARO-REMARKS               PIC X(120).
           05  WARO-CREATED-BY            PIC X(12).
           05  WARO-EXPIRY-DATE           PIC 9(8).
           05  WARO-EXPIRY-DATE-R REDEFINES WARO-EXPIRY-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARO-LIEN-FLAG             PIC X.
           05  WARO-PORT-OF-DISCHARGE     PIC X(5).
           05  WARO-BROKER-REF            PIC X(14).
           05  WARO-LINE-COUNT            PIC S9(9) COMP.
           05  WARO-SETTLEMENT-DATE       PIC 9(8).
           05  WARO-SETTLEMENT-DATE-R REDEFINES WARO-SETTLEMENT-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-FILLER          PIC X(39).
