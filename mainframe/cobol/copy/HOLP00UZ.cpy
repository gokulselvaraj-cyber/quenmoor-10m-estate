      * ==================================================================
      * COPYBOOK : HOLP00UZ - EMEA PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP00UZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(10).
           05  HOLP-CREATED-TS            PIC X(26).
           05  HOLP-VESSEL-NAME           PIC X(40).
           05  HOLP-SETTLEMENT-DATE       PIC 9(8).
           05  HOLP-SETTLEMENT-DATE-R REDEFINES HOLP-SETTLEMENT-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-EXPIRY-DATE           PIC 9(8).
           05  HOLP-EXPIRY-DATE-R REDEFINES HOLP-EXPIRY-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-EFFECTIVE-DATE        PIC 9(8).
           05  HOLP-EFFECTIVE-DATE-R REDEFINES HOLP-EFFECTIVE-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-CONTACT-EMAIL         PIC X(80).
           05  HOLP-COUNTRY-CODE          PIC X(2).
           05  HOLP-PERIL-CODE            PIC X(4).
           05  HOLP-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLP-UPDATED-TS            PIC X(26).
           05  HOLP-FILLER          PIC X(27).
