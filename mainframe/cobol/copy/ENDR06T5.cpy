      * ==================================================================
      * COPYBOOK : ENDR06T5 - NORDIC1REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR06T5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(10).
           05  ENDR-EXPIRY-DATE           PIC 9(8).
           05  ENDR-EXPIRY-DATE-R REDEFINES ENDR-EXPIRY-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-INSURED-NAME          PIC X(60).
           05  ENDR-TREATY-REF            PIC X(12).
           05  ENDR-EFFECTIVE-DATE        PIC 9(8).
           05  ENDR-EFFECTIVE-DATE-R REDEFINES ENDR-EFFECTIVE-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-PRIORITY              PIC S9(9) COMP.
           05  ENDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-REMARKS               PIC X(120).
           05  ENDR-PERIL-CODE            PIC X(4).
           05  ENDR-CANCELLED-FLAG        PIC X.
           05  ENDR-LINE-COUNT            PIC S9(9) COMP.
           05  ENDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-FILLER          PIC X(33).
