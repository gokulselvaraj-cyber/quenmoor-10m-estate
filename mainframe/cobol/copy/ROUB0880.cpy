      * ==================================================================
      * COPYBOOK : ROUB0880 - GULF1BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB0880.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(10).
           05  ROUB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUB-INSURED-NAME          PIC X(60).
           05  ROUB-CREATED-BY            PIC X(12).
           05  ROUB-CONTACT-EMAIL         PIC X(80).
           05  ROUB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUB-VESSEL-NAME           PIC X(40).
           05  ROUB-CURRENCY-CODE         PIC X(3).
           05  ROUB-EFFECTIVE-DATE        PIC 9(8).
           05  ROUB-EFFECTIVE-DATE-R REDEFINES ROUB-EFFECTIVE-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-PERIL-CODE            PIC X(4).
           05  ROUB-EXPIRY-DATE           PIC 9(8).
           05  ROUB-EXPIRY-DATE-R REDEFINES ROUB-EXPIRY-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-FILLER          PIC X(16).
