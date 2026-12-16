      * ==================================================================
      * COPYBOOK : TART03G5 - GULF TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART03G5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(16).
           05  TART-VOYAGE-REF            PIC X(16).
           05  TART-TREATY-REF            PIC X(12).
           05  TART-CREATED-BY            PIC X(12).
           05  TART-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TART-CANCELLED-FLAG        PIC X.
           05  TART-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TART-EFFECTIVE-DATE        PIC 9(8).
           05  TART-EFFECTIVE-DATE-R REDEFINES TART-EFFECTIVE-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TART-QUANTITY              PIC S9(9) COMP.
           05  TART-PORT-OF-LOADING       PIC X(5).
           05  TART-FILLER          PIC X(21).
