      * ==================================================================
      * COPYBOOK : ADJL02ZQ - IBERIA LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL02ZQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(10).
           05  ADJL-EFFECTIVE-DATE        PIC 9(8).
           05  ADJL-EFFECTIVE-DATE-R REDEFINES ADJL-EFFECTIVE-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-PORT-OF-LOADING       PIC X(5).
           05  ADJL-INSURED-NAME          PIC X(60).
           05  ADJL-CONTACT-EMAIL         PIC X(80).
           05  ADJL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJL-CURRENCY-CODE         PIC X(3).
           05  ADJL-QUANTITY              PIC S9(9) COMP.
           05  ADJL-LINE-COUNT            PIC S9(9) COMP.
           05  ADJL-CANCELLED-FLAG        PIC X.
           05  ADJL-TREATY-REF            PIC X(12).
           05  ADJL-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJL-REMARKS               PIC X(120).
           05  ADJL-FILLER          PIC X(30).
