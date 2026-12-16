      * ==================================================================
      * COPYBOOK : CURO04A3 - BALTIC OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO04A3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(16).
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURO-EXPIRY-DATE           PIC 9(8).
           05  CURO-EXPIRY-DATE-R REDEFINES CURO-EXPIRY-DATE.
               10  CURO-YYYY  PIC 9(4).
               10  CURO-MM    PIC 99.
               10  CURO-DD    PIC 99.
           05  CURO-PORT-OF-DISCHARGE     PIC X(5).
           05  CURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURO-VOYAGE-REF            PIC X(16).
           05  CURO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURO-FILLER          PIC X(19).
