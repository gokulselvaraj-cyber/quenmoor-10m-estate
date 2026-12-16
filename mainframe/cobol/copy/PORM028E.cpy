      * ==================================================================
      * COPYBOOK : PORM028E - NORDIC MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM028E.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(12).
           05  PORM-EXPIRY-DATE           PIC 9(8).
           05  PORM-EXPIRY-DATE-R REDEFINES PORM-EXPIRY-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-COUNTRY-CODE          PIC X(2).
           05  PORM-BROKER-REF            PIC X(14).
           05  PORM-VESSEL-NAME           PIC X(40).
           05  PORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORM-LINE-COUNT            PIC S9(9) COMP.
           05  PORM-CANCELLED-FLAG        PIC X.
           05  PORM-VOYAGE-REF            PIC X(16).
           05  PORM-FILLER          PIC X(30).
