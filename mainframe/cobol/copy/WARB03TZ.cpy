      * ==================================================================
      * COPYBOOK : WARB03TZ - GULF BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB03TZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(10).
           05  WARB-EXPIRY-DATE           PIC 9(8).
           05  WARB-EXPIRY-DATE-R REDEFINES WARB-EXPIRY-DATE.
               10  WARB-YYYY  PIC 9(4).
               10  WARB-MM    PIC 99.
               10  WARB-DD    PIC 99.
           05  WARB-PRIORITY              PIC S9(9) COMP.
           05  WARB-LINE-COUNT            PIC S9(9) COMP.
           05  WARB-CONTACT-EMAIL         PIC X(80).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-LIEN-FLAG             PIC X.
           05  WARB-CANCELLED-FLAG        PIC X.
           05  WARB-EFFECTIVE-DATE        PIC 9(8).
           05  WARB-EFFECTIVE-DATE-R REDEFINES WARB-EFFECTIVE-DATE.
               10  WARB-YYYY  PIC 9(4).
               10  WARB-MM    PIC 99.
               10  WARB-DD    PIC 99.
           05  WARB-CREATED-TS            PIC X(26).
           05  WARB-REMARKS               PIC X(120).
           05  WARB-INSURED-NAME          PIC X(60).
           05  WARB-QUANTITY              PIC S9(9) COMP.
           05  WARB-FILLER          PIC X(39).
