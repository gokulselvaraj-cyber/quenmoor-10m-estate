      * ==================================================================
      * COPYBOOK : PORM000E - MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM000E.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(12).
           05  PORM-TREATY-REF            PIC X(12).
           05  PORM-PRIORITY              PIC S9(9) COMP.
           05  PORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORM-INSURED-NAME          PIC X(60).
           05  PORM-EFFECTIVE-DATE        PIC 9(8).
           05  PORM-EFFECTIVE-DATE-R REDEFINES PORM-EFFECTIVE-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORM-CANCELLED-FLAG        PIC X.
           05  PORM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORM-FILLER          PIC X(30).
