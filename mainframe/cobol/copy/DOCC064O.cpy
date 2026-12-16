      * ==================================================================
      * COPYBOOK : DOCC064O - AMER1CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC064O.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(16).
           05  DOCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCC-APPROVED-FLAG         PIC X.
           05  DOCC-CURRENCY-CODE         PIC X(3).
           05  DOCC-COUNTRY-CODE          PIC X(2).
           05  DOCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCC-LIEN-FLAG             PIC X.
           05  DOCC-FILLER          PIC X(16).
