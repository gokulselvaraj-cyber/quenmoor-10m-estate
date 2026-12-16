      * ==================================================================
      * COPYBOOK : AUDO06U8 - NORDIC1OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO06U8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(16).
           05  AUDO-COUNTRY-CODE          PIC X(2).
           05  AUDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDO-INSURED-NAME          PIC X(60).
           05  AUDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDO-APPROVED-FLAG         PIC X.
           05  AUDO-LINE-COUNT            PIC S9(9) COMP.
           05  AUDO-EXPIRY-DATE           PIC 9(8).
           05  AUDO-EXPIRY-DATE-R REDEFINES AUDO-EXPIRY-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-CONTACT-EMAIL         PIC X(80).
           05  AUDO-FILLER          PIC X(24).
