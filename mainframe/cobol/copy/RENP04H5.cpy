      * ==================================================================
      * COPYBOOK : RENP04H5 - LEVANT PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP04H5.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(10).
           05  RENP-VOYAGE-REF            PIC X(16).
           05  RENP-EFFECTIVE-DATE        PIC 9(8).
           05  RENP-EFFECTIVE-DATE-R REDEFINES RENP-EFFECTIVE-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENP-EXPIRY-DATE           PIC 9(8).
           05  RENP-EXPIRY-DATE-R REDEFINES RENP-EXPIRY-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENP-BROKER-REF            PIC X(14).
           05  RENP-CANCELLED-FLAG        PIC X.
           05  RENP-FILLER          PIC X(33).
