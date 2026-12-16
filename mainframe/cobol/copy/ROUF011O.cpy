      * ==================================================================
      * COPYBOOK : ROUF011O - EMEA FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF011O.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(10).
           05  ROUF-PERIL-CODE            PIC X(4).
           05  ROUF-CANCELLED-FLAG        PIC X.
           05  ROUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-REMARKS               PIC X(120).
           05  ROUF-COUNTRY-CODE          PIC X(2).
           05  ROUF-BROKER-REF            PIC X(14).
           05  ROUF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUF-QUANTITY              PIC S9(9) COMP.
           05  ROUF-EXPIRY-DATE           PIC 9(8).
           05  ROUF-EXPIRY-DATE-R REDEFINES ROUF-EXPIRY-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-SETTLEMENT-DATE       PIC 9(8).
           05  ROUF-SETTLEMENT-DATE-R REDEFINES ROUF-SETTLEMENT-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-FILLER          PIC X(28).
