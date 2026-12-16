      * ==================================================================
      * COPYBOOK : LINO06DU - AMER1OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO06DU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(16).
           05  LINO-QUANTITY              PIC S9(9) COMP.
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-LINE-COUNT            PIC S9(9) COMP.
           05  LINO-APPROVED-FLAG         PIC X.
           05  LINO-SURVEYOR-REF          PIC X(12).
           05  LINO-EXPIRY-DATE           PIC 9(8).
           05  LINO-EXPIRY-DATE-R REDEFINES LINO-EXPIRY-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-CONTACT-EMAIL         PIC X(80).
           05  LINO-FILLER          PIC X(34).
