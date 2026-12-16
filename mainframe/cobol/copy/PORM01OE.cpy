      * ==================================================================
      * COPYBOOK : PORM01OE - AMER MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM01OE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(16).
           05  PORM-APPROVED-FLAG         PIC X.
           05  PORM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORM-CREATED-TS            PIC X(26).
           05  PORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORM-INSURED-NAME          PIC X(60).
           05  PORM-TREATY-REF            PIC X(12).
           05  PORM-EFFECTIVE-DATE        PIC 9(8).
           05  PORM-EFFECTIVE-DATE-R REDEFINES PORM-EFFECTIVE-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-CREATED-BY            PIC X(12).
           05  PORM-BROKER-REF            PIC X(14).
           05  PORM-FILLER          PIC X(30).
