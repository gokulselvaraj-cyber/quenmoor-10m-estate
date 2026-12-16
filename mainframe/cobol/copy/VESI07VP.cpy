      * ==================================================================
      * COPYBOOK : VESI07VP - GULF1INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI07VP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(12).
           05  VESI-APPROVED-FLAG         PIC X.
           05  VESI-EXPIRY-DATE           PIC 9(8).
           05  VESI-EXPIRY-DATE-R REDEFINES VESI-EXPIRY-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESI-CARGO-CLASS           PIC X(4).
           05  VESI-EFFECTIVE-DATE        PIC 9(8).
           05  VESI-EFFECTIVE-DATE-R REDEFINES VESI-EFFECTIVE-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-STATUS-CODE           PIC X(3).
           05  VESI-LIEN-FLAG             PIC X.
           05  VESI-COUNTRY-CODE          PIC X(2).
           05  VESI-PERIL-CODE            PIC X(4).
           05  VESI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESI-FILLER          PIC X(29).
