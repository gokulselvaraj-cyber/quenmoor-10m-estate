      * ==================================================================
      * COPYBOOK : PORM00KE - EMEA MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM00KE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(10).
           05  PORM-CONTACT-EMAIL         PIC X(80).
           05  PORM-CREATED-TS            PIC X(26).
           05  PORM-VESSEL-NAME           PIC X(40).
           05  PORM-EXPIRY-DATE           PIC 9(8).
           05  PORM-EXPIRY-DATE-R REDEFINES PORM-EXPIRY-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORM-CANCELLED-FLAG        PIC X.
           05  PORM-SETTLEMENT-DATE       PIC 9(8).
           05  PORM-SETTLEMENT-DATE-R REDEFINES PORM-SETTLEMENT-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-UPDATED-TS            PIC X(26).
           05  PORM-FILLER          PIC X(30).
