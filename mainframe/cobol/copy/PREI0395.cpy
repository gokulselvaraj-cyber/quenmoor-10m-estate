      * ==================================================================
      * COPYBOOK : PREI0395 - IBERIA INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI0395.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(16).
           05  PREI-VESSEL-NAME           PIC X(40).
           05  PREI-EXPIRY-DATE           PIC 9(8).
           05  PREI-EXPIRY-DATE-R REDEFINES PREI-EXPIRY-DATE.
               10  PREI-YYYY  PIC 9(4).
               10  PREI-MM    PIC 99.
               10  PREI-DD    PIC 99.
           05  PREI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREI-LIEN-FLAG             PIC X.
           05  PREI-PERIL-CODE            PIC X(4).
           05  PREI-CARGO-CLASS           PIC X(4).
           05  PREI-CREATED-BY            PIC X(12).
           05  PREI-FILLER          PIC X(33).
