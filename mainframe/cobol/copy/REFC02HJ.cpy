      * ==================================================================
      * COPYBOOK : REFC02HJ - NORDIC CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC02HJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(16).
           05  REFC-EXPIRY-DATE           PIC 9(8).
           05  REFC-EXPIRY-DATE-R REDEFINES REFC-EXPIRY-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-PERIL-CODE            PIC X(4).
           05  REFC-CONTACT-EMAIL         PIC X(80).
           05  REFC-PORT-OF-DISCHARGE     PIC X(5).
           05  REFC-EFFECTIVE-DATE        PIC 9(8).
           05  REFC-EFFECTIVE-DATE-R REDEFINES REFC-EFFECTIVE-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-QUANTITY              PIC S9(9) COMP.
           05  REFC-PRIORITY              PIC S9(9) COMP.
           05  REFC-FILLER          PIC X(23).
