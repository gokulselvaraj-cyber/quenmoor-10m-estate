      * ==================================================================
      * COPYBOOK : JOUM028Q - NORDIC MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM028Q.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(16).
           05  JOUM-PORT-OF-LOADING       PIC X(5).
           05  JOUM-INSURED-NAME          PIC X(60).
           05  JOUM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUM-LINE-COUNT            PIC S9(9) COMP.
           05  JOUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUM-EFFECTIVE-DATE        PIC 9(8).
           05  JOUM-EFFECTIVE-DATE-R REDEFINES JOUM-EFFECTIVE-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUM-FILLER          PIC X(18).
