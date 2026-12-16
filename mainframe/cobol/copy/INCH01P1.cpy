      * ==================================================================
      * COPYBOOK : INCH01P1 - AMER HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH01P1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(16).
           05  INCH-STATUS-CODE           PIC X(3).
           05  INCH-PORT-OF-DISCHARGE     PIC X(5).
           05  INCH-LINE-COUNT            PIC S9(9) COMP.
           05  INCH-APPROVED-FLAG         PIC X.
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-EXPIRY-DATE           PIC 9(8).
           05  INCH-EXPIRY-DATE-R REDEFINES INCH-EXPIRY-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-BROKER-REF            PIC X(14).
           05  INCH-TREATY-REF            PIC X(12).
           05  INCH-COUNTRY-CODE          PIC X(2).
           05  INCH-PORT-OF-LOADING       PIC X(5).
           05  INCH-FILLER          PIC X(29).
