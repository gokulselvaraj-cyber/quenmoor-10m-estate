      * ==================================================================
      * COPYBOOK : RETC0088 - CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC0088.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(10).
           05  RETC-COUNTRY-CODE          PIC X(2).
           05  RETC-BROKER-REF            PIC X(14).
           05  RETC-PORT-OF-DISCHARGE     PIC X(5).
           05  RETC-LIEN-FLAG             PIC X.
           05  RETC-CREATED-BY            PIC X(12).
           05  RETC-CURRENCY-CODE         PIC X(3).
           05  RETC-EXPIRY-DATE           PIC 9(8).
           05  RETC-EXPIRY-DATE-R REDEFINES RETC-EXPIRY-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-CARGO-CLASS           PIC X(4).
           05  RETC-FILLER          PIC X(24).
