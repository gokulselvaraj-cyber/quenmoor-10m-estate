      * ==================================================================
      * COPYBOOK : ROUM00OC - EMEA MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM00OC.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(16).
           05  ROUM-APPROVED-FLAG         PIC X.
           05  ROUM-INSURED-NAME          PIC X(60).
           05  ROUM-STATUS-CODE           PIC X(3).
           05  ROUM-CANCELLED-FLAG        PIC X.
           05  ROUM-EXPIRY-DATE           PIC 9(8).
           05  ROUM-EXPIRY-DATE-R REDEFINES ROUM-EXPIRY-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUM-CREATED-BY            PIC X(12).
           05  ROUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUM-PORT-OF-LOADING       PIC X(5).
           05  ROUM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUM-CONTACT-EMAIL         PIC X(80).
           05  ROUM-CREATED-TS            PIC X(26).
           05  ROUM-FILLER          PIC X(28).
