      * ==================================================================
      * COPYBOOK : RATH00ZS - EMEA HULL RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATH00ZS.
           05  RATH-REC-TYPE        PIC X(2).
           05  RATH-RATE-NO               PIC X(12).
           05  RATH-HULL-REF              PIC X(12).
           05  RATH-PORT-OF-DISCHARGE     PIC X(5).
           05  RATH-EXPIRY-DATE           PIC 9(8).
           05  RATH-EXPIRY-DATE-R REDEFINES RATH-EXPIRY-DATE.
               10  RATH-YYYY  PIC 9(4).
               10  RATH-MM    PIC 99.
               10  RATH-DD    PIC 99.
           05  RATH-CARGO-CLASS           PIC X(4).
           05  RATH-CONTACT-EMAIL         PIC X(80).
           05  RATH-VESSEL-NAME           PIC X(40).
           05  RATH-BROKER-REF            PIC X(14).
           05  RATH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATH-CREATED-TS            PIC X(26).
           05  RATH-CREATED-BY            PIC X(12).
           05  RATH-FILLER          PIC X(32).
