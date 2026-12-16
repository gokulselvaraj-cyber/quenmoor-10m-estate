      * ==================================================================
      * COPYBOOK : LINO00TU - EMEA OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO00TU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(12).
           05  LINO-STATUS-CODE           PIC X(3).
           05  LINO-QUANTITY              PIC S9(9) COMP.
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-SETTLEMENT-DATE       PIC 9(8).
           05  LINO-SETTLEMENT-DATE-R REDEFINES LINO-SETTLEMENT-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-UPDATED-TS            PIC X(26).
           05  LINO-EXPIRY-DATE           PIC 9(8).
           05  LINO-EXPIRY-DATE-R REDEFINES LINO-EXPIRY-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-CARGO-CLASS           PIC X(4).
           05  LINO-CONTACT-EMAIL         PIC X(80).
           05  LINO-FILLER          PIC X(34).
