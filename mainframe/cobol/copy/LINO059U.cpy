      * ==================================================================
      * COPYBOOK : LINO059U - EMEA1OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO059U.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(16).
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINO-PRIORITY              PIC S9(9) COMP.
           05  LINO-CONTACT-EMAIL         PIC X(80).
           05  LINO-CREATED-BY            PIC X(12).
           05  LINO-EXPIRY-DATE           PIC 9(8).
           05  LINO-EXPIRY-DATE-R REDEFINES LINO-EXPIRY-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-APPROVED-FLAG         PIC X.
           05  LINO-CARGO-CLASS           PIC X(4).
           05  LINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINO-FILLER          PIC X(34).
