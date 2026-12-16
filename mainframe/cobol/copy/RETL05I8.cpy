      * ==================================================================
      * COPYBOOK : RETL05I8 - EMEA1LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL05I8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(10).
           05  RETL-INSURED-NAME          PIC X(60).
           05  RETL-CREATED-TS            PIC X(26).
           05  RETL-EXPIRY-DATE           PIC 9(8).
           05  RETL-EXPIRY-DATE-R REDEFINES RETL-EXPIRY-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-CREATED-BY            PIC X(12).
           05  RETL-PORT-OF-LOADING       PIC X(5).
           05  RETL-LINE-COUNT            PIC S9(9) COMP.
           05  RETL-SETTLEMENT-DATE       PIC 9(8).
           05  RETL-SETTLEMENT-DATE-R REDEFINES RETL-SETTLEMENT-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-CONTACT-EMAIL         PIC X(80).
           05  RETL-APPROVED-FLAG         PIC X.
           05  RETL-REMARKS               PIC X(120).
           05  RETL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETL-STATUS-CODE           PIC X(3).
           05  RETL-FILLER          PIC X(24).
