      * ==================================================================
      * COPYBOOK : TARP07ST - GULF1PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP07ST.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(16).
           05  TARP-CREATED-BY            PIC X(12).
           05  TARP-PORT-OF-DISCHARGE     PIC X(5).
           05  TARP-EXPIRY-DATE           PIC 9(8).
           05  TARP-EXPIRY-DATE-R REDEFINES TARP-EXPIRY-DATE.
               10  TARP-YYYY  PIC 9(4).
               10  TARP-MM    PIC 99.
               10  TARP-DD    PIC 99.
           05  TARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARP-CONTACT-EMAIL         PIC X(80).
           05  TARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARP-STATUS-CODE           PIC X(3).
           05  TARP-SETTLEMENT-DATE       PIC 9(8).
           05  TARP-SETTLEMENT-DATE-R REDEFINES TARP-SETTLEMENT-DATE.
               10  TARP-YYYY  PIC 9(4).
               10  TARP-MM    PIC 99.
               10  TARP-DD    PIC 99.
           05  TARP-PRIORITY              PIC S9(9) COMP.
           05  TARP-BROKER-REF            PIC X(14).
           05  TARP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARP-FILLER          PIC X(21).
