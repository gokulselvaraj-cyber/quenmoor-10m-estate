      * ==================================================================
      * COPYBOOK : INCL02HD - NORDIC LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL02HD.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(12).
           05  INCL-TREATY-REF            PIC X(12).
           05  INCL-SETTLEMENT-DATE       PIC 9(8).
           05  INCL-SETTLEMENT-DATE-R REDEFINES INCL-SETTLEMENT-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCL-LIEN-FLAG             PIC X.
           05  INCL-CURRENCY-CODE         PIC X(3).
           05  INCL-CARGO-CLASS           PIC X(4).
           05  INCL-PORT-OF-DISCHARGE     PIC X(5).
           05  INCL-CANCELLED-FLAG        PIC X.
           05  INCL-EFFECTIVE-DATE        PIC 9(8).
           05  INCL-EFFECTIVE-DATE-R REDEFINES INCL-EFFECTIVE-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCL-VESSEL-NAME           PIC X(40).
           05  INCL-FILLER          PIC X(17).
