      * ==================================================================
      * COPYBOOK : ROUL04R0 - LEVANT LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL04R0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(12).
           05  ROUL-VESSEL-NAME           PIC X(40).
           05  ROUL-SETTLEMENT-DATE       PIC 9(8).
           05  ROUL-SETTLEMENT-DATE-R REDEFINES ROUL-SETTLEMENT-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-STATUS-CODE           PIC X(3).
           05  ROUL-SURVEYOR-REF          PIC X(12).
           05  ROUL-QUANTITY              PIC S9(9) COMP.
           05  ROUL-COUNTRY-CODE          PIC X(2).
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-APPROVED-FLAG         PIC X.
           05  ROUL-EXPIRY-DATE           PIC 9(8).
           05  ROUL-EXPIRY-DATE-R REDEFINES ROUL-EXPIRY-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-CARGO-CLASS           PIC X(4).
           05  ROUL-FILLER          PIC X(28).
