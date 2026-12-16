      * ==================================================================
      * COPYBOOK : INST07Z3 - GULF1TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST07Z3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-EFFECTIVE-DATE        PIC 9(8).
           05  INST-EFFECTIVE-DATE-R REDEFINES INST-EFFECTIVE-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-CONTACT-EMAIL         PIC X(80).
           05  INST-PORT-OF-LOADING       PIC X(5).
           05  INST-TREATY-REF            PIC X(12).
           05  INST-SETTLEMENT-DATE       PIC 9(8).
           05  INST-SETTLEMENT-DATE-R REDEFINES INST-SETTLEMENT-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-LIEN-FLAG             PIC X.
           05  INST-LINE-COUNT            PIC S9(9) COMP.
           05  INST-FILLER          PIC X(31).
