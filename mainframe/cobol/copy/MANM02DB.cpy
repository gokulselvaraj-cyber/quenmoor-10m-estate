      * ==================================================================
      * COPYBOOK : MANM02DB - NORDIC MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM02DB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(10).
           05  MANM-SETTLEMENT-DATE       PIC 9(8).
           05  MANM-SETTLEMENT-DATE-R REDEFINES MANM-SETTLEMENT-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-APPROVED-FLAG         PIC X.
           05  MANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANM-CANCELLED-FLAG        PIC X.
           05  MANM-CURRENCY-CODE         PIC X(3).
           05  MANM-CREATED-TS            PIC X(26).
           05  MANM-CONTACT-EMAIL         PIC X(80).
           05  MANM-FILLER          PIC X(39).
