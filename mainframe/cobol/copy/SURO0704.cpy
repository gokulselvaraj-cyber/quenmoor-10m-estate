      * ==================================================================
      * COPYBOOK : SURO0704 - NORDIC1OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO0704.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(10).
           05  SURO-CONTACT-EMAIL         PIC X(80).
           05  SURO-SETTLEMENT-DATE       PIC 9(8).
           05  SURO-SETTLEMENT-DATE-R REDEFINES SURO-SETTLEMENT-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-LIEN-FLAG             PIC X.
           05  SURO-CREATED-TS            PIC X(26).
           05  SURO-PRIORITY              PIC S9(9) COMP.
           05  SURO-EXPIRY-DATE           PIC 9(8).
           05  SURO-EXPIRY-DATE-R REDEFINES SURO-EXPIRY-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-UPDATED-TS            PIC X(26).
           05  SURO-FILLER          PIC X(20).
