      * ==================================================================
      * COPYBOOK : ROUM07CC - IBERIA1MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM07CC.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(10).
           05  ROUM-TREATY-REF            PIC X(12).
           05  ROUM-QUANTITY              PIC S9(9) COMP.
           05  ROUM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUM-EXPIRY-DATE           PIC 9(8).
           05  ROUM-EXPIRY-DATE-R REDEFINES ROUM-EXPIRY-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-INSURED-NAME          PIC X(60).
           05  ROUM-EFFECTIVE-DATE        PIC 9(8).
           05  ROUM-EFFECTIVE-DATE-R REDEFINES ROUM-EFFECTIVE-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-PORT-OF-LOADING       PIC X(5).
           05  ROUM-FILLER          PIC X(28).
