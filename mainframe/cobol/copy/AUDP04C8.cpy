      * ==================================================================
      * COPYBOOK : AUDP04C8 - BALTIC PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP04C8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(12).
           05  AUDP-EFFECTIVE-DATE        PIC 9(8).
           05  AUDP-EFFECTIVE-DATE-R REDEFINES AUDP-EFFECTIVE-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-CANCELLED-FLAG        PIC X.
           05  AUDP-TREATY-REF            PIC X(12).
           05  AUDP-PERIL-CODE            PIC X(4).
           05  AUDP-INSURED-NAME          PIC X(60).
           05  AUDP-CONTACT-EMAIL         PIC X(80).
           05  AUDP-REMARKS               PIC X(120).
           05  AUDP-EXPIRY-DATE           PIC 9(8).
           05  AUDP-EXPIRY-DATE-R REDEFINES AUDP-EXPIRY-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-FILLER          PIC X(24).
