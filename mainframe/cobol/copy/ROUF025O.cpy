      * ==================================================================
      * COPYBOOK : ROUF025O - AMER FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF025O.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(10).
           05  ROUF-TREATY-REF            PIC X(12).
           05  ROUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUF-CURRENCY-CODE         PIC X(3).
           05  ROUF-SETTLEMENT-DATE       PIC 9(8).
           05  ROUF-SETTLEMENT-DATE-R REDEFINES ROUF-SETTLEMENT-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-PERIL-CODE            PIC X(4).
           05  ROUF-SURVEYOR-REF          PIC X(12).
           05  ROUF-CARGO-CLASS           PIC X(4).
           05  ROUF-PORT-OF-LOADING       PIC X(5).
           05  ROUF-EXPIRY-DATE           PIC 9(8).
           05  ROUF-EXPIRY-DATE-R REDEFINES ROUF-EXPIRY-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-QUANTITY              PIC S9(9) COMP.
           05  ROUF-FILLER          PIC X(28).
