      * ==================================================================
      * COPYBOOK : PORM07SE - GULF1MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM07SE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(10).
           05  PORM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORM-BROKER-REF            PIC X(14).
           05  PORM-EXPIRY-DATE           PIC 9(8).
           05  PORM-EXPIRY-DATE-R REDEFINES PORM-EXPIRY-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORM-REMARKS               PIC X(120).
           05  PORM-PERIL-CODE            PIC X(4).
           05  PORM-SURVEYOR-REF          PIC X(12).
           05  PORM-PORT-OF-LOADING       PIC X(5).
           05  PORM-FILLER          PIC X(30).
