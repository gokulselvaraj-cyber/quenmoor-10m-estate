      * ==================================================================
      * COPYBOOK : ROUM02CC - NORDIC MARINE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUM02CC.
           05  ROUM-REC-TYPE        PIC X(2).
           05  ROUM-ROUTE-NO              PIC X(12).
           05  ROUM-MARINE-REF            PIC X(16).
           05  ROUM-LINE-COUNT            PIC S9(9) COMP.
           05  ROUM-EFFECTIVE-DATE        PIC 9(8).
           05  ROUM-EFFECTIVE-DATE-R REDEFINES ROUM-EFFECTIVE-DATE.
               10  ROUM-YYYY  PIC 9(4).
               10  ROUM-MM    PIC 99.
               10  ROUM-DD    PIC 99.
           05  ROUM-TREATY-REF            PIC X(12).
           05  ROUM-PERIL-CODE            PIC X(4).
           05  ROUM-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUM-SURVEYOR-REF          PIC X(12).
           05  ROUM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUM-FILLER          PIC X(28).
