      * ==================================================================
      * COPYBOOK : HOLB02PN - NORDIC BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB02PN.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLB-INSURED-NAME          PIC X(60).
           05  HOLB-PRIORITY              PIC S9(9) COMP.
           05  HOLB-CURRENCY-CODE         PIC X(3).
           05  HOLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLB-EFFECTIVE-DATE        PIC 9(8).
           05  HOLB-EFFECTIVE-DATE-R REDEFINES HOLB-EFFECTIVE-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-FILLER          PIC X(27).
