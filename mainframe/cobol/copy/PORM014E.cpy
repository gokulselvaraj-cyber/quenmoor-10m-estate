      * ==================================================================
      * COPYBOOK : PORM014E - APAC MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM014E.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(16).
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-UPDATED-TS            PIC X(26).
           05  PORM-VESSEL-NAME           PIC X(40).
           05  PORM-SURVEYOR-REF          PIC X(12).
           05  PORM-CREATED-BY            PIC X(12).
           05  PORM-SETTLEMENT-DATE       PIC 9(8).
           05  PORM-SETTLEMENT-DATE-R REDEFINES PORM-SETTLEMENT-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-INSURED-NAME          PIC X(60).
           05  PORM-CONTACT-EMAIL         PIC X(80).
           05  PORM-CURRENCY-CODE         PIC X(3).
           05  PORM-EFFECTIVE-DATE        PIC 9(8).
           05  PORM-EFFECTIVE-DATE-R REDEFINES PORM-EFFECTIVE-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-PERIL-CODE            PIC X(4).
           05  PORM-FILLER          PIC X(30).
