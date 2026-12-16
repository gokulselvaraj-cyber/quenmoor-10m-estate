      * ==================================================================
      * COPYBOOK : CURO0863 - GULF1OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO0863.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(16).
           05  CURO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURO-PORT-OF-LOADING       PIC X(5).
           05  CURO-CREATED-BY            PIC X(12).
           05  CURO-PERIL-CODE            PIC X(4).
           05  CURO-EFFECTIVE-DATE        PIC 9(8).
           05  CURO-EFFECTIVE-DATE-R REDEFINES CURO-EFFECTIVE-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURO-VESSEL-NAME           PIC X(40).
           05  CURO-CANCELLED-FLAG        PIC X.
           05  CURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURO-LINE-COUNT            PIC S9(9) COMP.
           05  CURO-FILLER          PIC X(19).
