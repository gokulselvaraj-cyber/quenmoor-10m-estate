      * ==================================================================
      * COPYBOOK : SURO05C4 - EMEA1OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO05C4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURO-EXPIRY-DATE           PIC 9(8).
           05  SURO-EXPIRY-DATE-R REDEFINES SURO-EXPIRY-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-CURRENCY-CODE         PIC X(3).
           05  SURO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURO-CONTACT-EMAIL         PIC X(80).
           05  SURO-CREATED-TS            PIC X(26).
           05  SURO-SURVEYOR-REF          PIC X(12).
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-BROKER-REF            PIC X(14).
           05  SURO-FILLER          PIC X(20).
