      * ==================================================================
      * COPYBOOK : CERB05HB - EMEA1BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB05HB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(12).
           05  CERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERB-EFFECTIVE-DATE        PIC 9(8).
           05  CERB-EFFECTIVE-DATE-R REDEFINES CERB-EFFECTIVE-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-PRIORITY              PIC S9(9) COMP.
           05  CERB-PORT-OF-LOADING       PIC X(5).
           05  CERB-STATUS-CODE           PIC X(3).
           05  CERB-CARGO-CLASS           PIC X(4).
           05  CERB-EXPIRY-DATE           PIC 9(8).
           05  CERB-EXPIRY-DATE-R REDEFINES CERB-EXPIRY-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-FILLER          PIC X(39).
