      * ==================================================================
      * COPYBOOK : CERH07VZ - GULF1HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH07VZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(10).
           05  CERH-CONTACT-EMAIL         PIC X(80).
           05  CERH-CREATED-BY            PIC X(12).
           05  CERH-EXPIRY-DATE           PIC 9(8).
           05  CERH-EXPIRY-DATE-R REDEFINES CERH-EXPIRY-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-SETTLEMENT-DATE       PIC 9(8).
           05  CERH-SETTLEMENT-DATE-R REDEFINES CERH-SETTLEMENT-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-CARGO-CLASS           PIC X(4).
           05  CERH-PERIL-CODE            PIC X(4).
           05  CERH-PRIORITY              PIC S9(9) COMP.
           05  CERH-APPROVED-FLAG         PIC X.
           05  CERH-FILLER          PIC X(39).
