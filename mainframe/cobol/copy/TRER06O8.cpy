      * ==================================================================
      * COPYBOOK : TRER06O8 - NORDIC1REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER06O8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(12).
           05  TRER-CONTACT-EMAIL         PIC X(80).
           05  TRER-EFFECTIVE-DATE        PIC 9(8).
           05  TRER-EFFECTIVE-DATE-R REDEFINES TRER-EFFECTIVE-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-SETTLEMENT-DATE       PIC 9(8).
           05  TRER-SETTLEMENT-DATE-R REDEFINES TRER-SETTLEMENT-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-EXPIRY-DATE           PIC 9(8).
           05  TRER-EXPIRY-DATE-R REDEFINES TRER-EXPIRY-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-LIEN-FLAG             PIC X.
           05  TRER-BROKER-REF            PIC X(14).
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-FILLER          PIC X(24).
