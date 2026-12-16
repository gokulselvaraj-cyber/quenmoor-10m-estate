      * ==================================================================
      * COPYBOOK : CURO04U3 - LEVANT OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO04U3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(16).
           05  CURO-PORT-OF-LOADING       PIC X(5).
           05  CURO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURO-BROKER-REF            PIC X(14).
           05  CURO-EXPIRY-DATE           PIC 9(8).
           05  CURO-EXPIRY-DATE-R REDEFINES CURO-EXPIRY-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-LIEN-FLAG             PIC X.
           05  CURO-CREATED-BY            PIC X(12).
           05  CURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURO-CANCELLED-FLAG        PIC X.
           05  CURO-PERIL-CODE            PIC X(4).
           05  CURO-CREATED-TS            PIC X(26).
           05  CURO-FILLER          PIC X(19).
