      * ==================================================================
      * COPYBOOK : CURO06I3 - AMER1OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO06I3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(12).
           05  CURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURO-REMARKS               PIC X(120).
           05  CURO-EXPIRY-DATE           PIC 9(8).
           05  CURO-EXPIRY-DATE-R REDEFINES CURO-EXPIRY-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURO-CANCELLED-FLAG        PIC X.
           05  CURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURO-CONTACT-EMAIL         PIC X(80).
           05  CURO-COUNTRY-CODE          PIC X(2).
           05  CURO-LINE-COUNT            PIC S9(9) COMP.
           05  CURO-FILLER          PIC X(19).
