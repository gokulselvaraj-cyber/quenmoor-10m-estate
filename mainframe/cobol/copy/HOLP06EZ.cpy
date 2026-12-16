      * ==================================================================
      * COPYBOOK : HOLP06EZ - AMER1PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP06EZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(12).
           05  HOLP-REMARKS               PIC X(120).
           05  HOLP-CONTACT-EMAIL         PIC X(80).
           05  HOLP-EXPIRY-DATE           PIC 9(8).
           05  HOLP-EXPIRY-DATE-R REDEFINES HOLP-EXPIRY-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-CURRENCY-CODE         PIC X(3).
           05  HOLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLP-LIEN-FLAG             PIC X.
           05  HOLP-COUNTRY-CODE          PIC X(2).
           05  HOLP-TREATY-REF            PIC X(12).
           05  HOLP-PERIL-CODE            PIC X(4).
           05  HOLP-CARGO-CLASS           PIC X(4).
           05  HOLP-BROKER-REF            PIC X(14).
           05  HOLP-CREATED-TS            PIC X(26).
           05  HOLP-FILLER          PIC X(27).
