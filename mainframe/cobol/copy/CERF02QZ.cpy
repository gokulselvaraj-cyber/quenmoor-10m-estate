      * ==================================================================
      * COPYBOOK : CERF02QZ - NORDIC FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF02QZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-UPDATED-TS            PIC X(26).
           05  CERF-PORT-OF-DISCHARGE     PIC X(5).
           05  CERF-SURVEYOR-REF          PIC X(12).
           05  CERF-CANCELLED-FLAG        PIC X.
           05  CERF-LIEN-FLAG             PIC X.
           05  CERF-INSURED-NAME          PIC X(60).
           05  CERF-QUANTITY              PIC S9(9) COMP.
           05  CERF-CARGO-CLASS           PIC X(4).
           05  CERF-EXPIRY-DATE           PIC 9(8).
           05  CERF-EXPIRY-DATE-R REDEFINES CERF-EXPIRY-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-CURRENCY-CODE         PIC X(3).
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-FILLER          PIC X(27).
