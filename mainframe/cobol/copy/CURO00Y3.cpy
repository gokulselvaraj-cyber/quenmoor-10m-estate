      * ==================================================================
      * COPYBOOK : CURO00Y3 - EMEA OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO00Y3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(12).
           05  CURO-CONTACT-EMAIL         PIC X(80).
           05  CURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURO-REMARKS               PIC X(120).
           05  CURO-VOYAGE-REF            PIC X(16).
           05  CURO-QUANTITY              PIC S9(9) COMP.
           05  CURO-LINE-COUNT            PIC S9(9) COMP.
           05  CURO-VESSEL-NAME           PIC X(40).
           05  CURO-CANCELLED-FLAG        PIC X.
           05  CURO-EXPIRY-DATE           PIC 9(8).
           05  CURO-EXPIRY-DATE-R REDEFINES CURO-EXPIRY-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-APPROVED-FLAG         PIC X.
           05  CURO-SURVEYOR-REF          PIC X(12).
           05  CURO-LIEN-FLAG             PIC X.
           05  CURO-FILLER          PIC X(19).
