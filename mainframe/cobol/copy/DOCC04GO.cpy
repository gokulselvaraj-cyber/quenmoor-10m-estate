      * ==================================================================
      * COPYBOOK : DOCC04GO - LEVANT CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC04GO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(16).
           05  DOCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCC-CANCELLED-FLAG        PIC X.
           05  DOCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCC-CREATED-TS            PIC X(26).
           05  DOCC-EXPIRY-DATE           PIC 9(8).
           05  DOCC-EXPIRY-DATE-R REDEFINES DOCC-EXPIRY-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCC-COUNTRY-CODE          PIC X(2).
           05  DOCC-SURVEYOR-REF          PIC X(12).
           05  DOCC-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCC-FILLER          PIC X(16).
