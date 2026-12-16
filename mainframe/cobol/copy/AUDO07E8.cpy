      * ==================================================================
      * COPYBOOK : AUDO07E8 - IBERIA1OFFSHORE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDO07E8.
           05  AUDO-REC-TYPE        PIC X(2).
           05  AUDO-AUDIT-NO              PIC X(12).
           05  AUDO-OFFSHORE-REF          PIC X(16).
           05  AUDO-APPROVED-FLAG         PIC X.
           05  AUDO-EXPIRY-DATE           PIC 9(8).
           05  AUDO-EXPIRY-DATE-R REDEFINES AUDO-EXPIRY-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-VOYAGE-REF            PIC X(16).
           05  AUDO-EFFECTIVE-DATE        PIC 9(8).
           05  AUDO-EFFECTIVE-DATE-R REDEFINES AUDO-EFFECTIVE-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDO-SETTLEMENT-DATE       PIC 9(8).
           05  AUDO-SETTLEMENT-DATE-R REDEFINES AUDO-SETTLEMENT-DATE.
               10  AUDO-YYYY  PIC 9(4).
               10  AUDO-MM    PIC 99.
               10  AUDO-DD    PIC 99.
           05  AUDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDO-CONTACT-EMAIL         PIC X(80).
           05  AUDO-STATUS-CODE           PIC X(3).
           05  AUDO-INSURED-NAME          PIC X(60).
           05  AUDO-LINE-COUNT            PIC S9(9) COMP.
           05  AUDO-SURVEYOR-REF          PIC X(12).
           05  AUDO-FILLER          PIC X(24).
