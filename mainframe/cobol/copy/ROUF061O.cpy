      * ==================================================================
      * COPYBOOK : ROUF061O - APAC1FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF061O.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(10).
           05  ROUF-PERIL-CODE            PIC X(4).
           05  ROUF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUF-CONTACT-EMAIL         PIC X(80).
           05  ROUF-STATUS-CODE           PIC X(3).
           05  ROUF-COUNTRY-CODE          PIC X(2).
           05  ROUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-SURVEYOR-REF          PIC X(12).
           05  ROUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUF-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUF-SETTLEMENT-DATE       PIC 9(8).
           05  ROUF-SETTLEMENT-DATE-R REDEFINES ROUF-SETTLEMENT-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-CARGO-CLASS           PIC X(4).
           05  ROUF-FILLER          PIC X(28).
