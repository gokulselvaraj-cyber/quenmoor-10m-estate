      * ==================================================================
      * COPYBOOK : TARP050T - EMEA1PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP050T.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(16).
           05  TARP-SETTLEMENT-DATE       PIC 9(8).
           05  TARP-SETTLEMENT-DATE-R REDEFINES TARP-SETTLEMENT-DATE.
               10  TARP-YYYY  PIC 9(4).
               10  TARP-MM    PIC 99.
               10  TARP-DD    PIC 99.
           05  TARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARP-QUANTITY              PIC S9(9) COMP.
           05  TARP-EFFECTIVE-DATE        PIC 9(8).
           05  TARP-EFFECTIVE-DATE-R REDEFINES TARP-EFFECTIVE-DATE.
               10  TARP-YYYY  PIC 9(4).
               10  TARP-MM    PIC 99.
               10  TARP-DD    PIC 99.
           05  TARP-VOYAGE-REF            PIC X(16).
           05  TARP-SURVEYOR-REF          PIC X(12).
           05  TARP-LIEN-FLAG             PIC X.
           05  TARP-CANCELLED-FLAG        PIC X.
           05  TARP-FILLER          PIC X(21).
