      * ==================================================================
      * COPYBOOK : INSO049R - BALTIC OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO049R.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(10).
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-PORT-OF-LOADING       PIC X(5).
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-EXPIRY-DATE           PIC 9(8).
           05  INSO-EXPIRY-DATE-R REDEFINES INSO-EXPIRY-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-PRIORITY              PIC S9(9) COMP.
           05  INSO-FILLER          PIC X(31).
