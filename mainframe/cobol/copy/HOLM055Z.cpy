      * ==================================================================
      * COPYBOOK : HOLM055Z - EMEA1MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM055Z.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(10).
           05  HOLM-REMARKS               PIC X(120).
           05  HOLM-CONTACT-EMAIL         PIC X(80).
           05  HOLM-VESSEL-NAME           PIC X(40).
           05  HOLM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLM-PORT-OF-LOADING       PIC X(5).
           05  HOLM-CURRENCY-CODE         PIC X(3).
           05  HOLM-SETTLEMENT-DATE       PIC 9(8).
           05  HOLM-SETTLEMENT-DATE-R REDEFINES HOLM-SETTLEMENT-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLM-FILLER          PIC X(39).
