      * ==================================================================
      * COPYBOOK : PORP055E - EMEA1PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP055E.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(10).
           05  PORP-EFFECTIVE-DATE        PIC 9(8).
           05  PORP-EFFECTIVE-DATE-R REDEFINES PORP-EFFECTIVE-DATE.
               10  PORP-YYYY  PIC 9(4).
               10  PORP-MM    PIC 99.
               10  PORP-DD    PIC 99.
           05  PORP-CREATED-BY            PIC X(12).
           05  PORP-CURRENCY-CODE         PIC X(3).
           05  PORP-PORT-OF-LOADING       PIC X(5).
           05  PORP-EXPIRY-DATE           PIC 9(8).
           05  PORP-EXPIRY-DATE-R REDEFINES PORP-EXPIRY-DATE.
               10  PORP-YYYY  PIC 9(4).
               10  PORP-MM    PIC 99.
               10  PORP-DD    PIC 99.
           05  PORP-VESSEL-NAME           PIC X(40).
           05  PORP-LINE-COUNT            PIC S9(9) COMP.
           05  PORP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORP-BROKER-REF            PIC X(14).
           05  PORP-INSURED-NAME          PIC X(60).
           05  PORP-CONTACT-EMAIL         PIC X(80).
           05  PORP-FILLER          PIC X(18).
