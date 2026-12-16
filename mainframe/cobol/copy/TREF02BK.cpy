      * ==================================================================
      * COPYBOOK : TREF02BK - NORDIC FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF02BK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(10).
           05  TREF-COUNTRY-CODE          PIC X(2).
           05  TREF-PORT-OF-DISCHARGE     PIC X(5).
           05  TREF-SURVEYOR-REF          PIC X(12).
           05  TREF-LINE-COUNT            PIC S9(9) COMP.
           05  TREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREF-CANCELLED-FLAG        PIC X.
           05  TREF-LIEN-FLAG             PIC X.
           05  TREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREF-PORT-OF-LOADING       PIC X(5).
           05  TREF-TREATY-REF            PIC X(12).
           05  TREF-EFFECTIVE-DATE        PIC 9(8).
           05  TREF-EFFECTIVE-DATE-R REDEFINES TREF-EFFECTIVE-DATE.
               10  TREF-YYYY  PIC 9(4).
               10  TREF-MM    PIC 99.
               10  TREF-DD    PIC 99.
           05  TREF-FILLER          PIC X(24).
