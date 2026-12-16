      * ==================================================================
      * COPYBOOK : ROUF02PO - NORDIC FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF02PO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(16).
           05  ROUF-CREATED-BY            PIC X(12).
           05  ROUF-TREATY-REF            PIC X(12).
           05  ROUF-CARGO-CLASS           PIC X(4).
           05  ROUF-UPDATED-TS            PIC X(26).
           05  ROUF-CURRENCY-CODE         PIC X(3).
           05  ROUF-APPROVED-FLAG         PIC X.
           05  ROUF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUF-PERIL-CODE            PIC X(4).
           05  ROUF-EFFECTIVE-DATE        PIC 9(8).
           05  ROUF-EFFECTIVE-DATE-R REDEFINES ROUF-EFFECTIVE-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUF-FILLER          PIC X(28).
