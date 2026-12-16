      * ==================================================================
      * COPYBOOK : SLIM024H - AMER MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM024H.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(12).
           05  SLIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIM-VESSEL-NAME           PIC X(40).
           05  SLIM-EXPIRY-DATE           PIC 9(8).
           05  SLIM-EXPIRY-DATE-R REDEFINES SLIM-EXPIRY-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-CONTACT-EMAIL         PIC X(80).
           05  SLIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-SETTLEMENT-DATE       PIC 9(8).
           05  SLIM-SETTLEMENT-DATE-R REDEFINES SLIM-SETTLEMENT-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-QUANTITY              PIC S9(9) COMP.
           05  SLIM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIM-BROKER-REF            PIC X(14).
           05  SLIM-FILLER          PIC X(33).
