      * ==================================================================
      * COPYBOOK : CURO0723 - NORDIC1OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO0723.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(12).
           05  CURO-SURVEYOR-REF          PIC X(12).
           05  CURO-PORT-OF-DISCHARGE     PIC X(5).
           05  CURO-CARGO-CLASS           PIC X(4).
           05  CURO-QUANTITY              PIC S9(9) COMP.
           05  CURO-BROKER-REF            PIC X(14).
           05  CURO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURO-PORT-OF-LOADING       PIC X(5).
           05  CURO-COUNTRY-CODE          PIC X(2).
           05  CURO-FILLER          PIC X(19).
