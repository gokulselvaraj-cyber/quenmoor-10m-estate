      * ==================================================================
      * COPYBOOK : PORM03WE - BALTIC MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM03WE.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(12).
           05  PORM-CREATED-TS            PIC X(26).
           05  PORM-SETTLEMENT-DATE       PIC 9(8).
           05  PORM-SETTLEMENT-DATE-R REDEFINES PORM-SETTLEMENT-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-PORT-OF-LOADING       PIC X(5).
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-STATUS-CODE           PIC X(3).
           05  PORM-CONTACT-EMAIL         PIC X(80).
           05  PORM-CARGO-CLASS           PIC X(4).
           05  PORM-REMARKS               PIC X(120).
           05  PORM-FILLER          PIC X(30).
