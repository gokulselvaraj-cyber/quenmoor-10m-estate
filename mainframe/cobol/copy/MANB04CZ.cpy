      * ==================================================================
      * COPYBOOK : MANB04CZ - BALTIC BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB04CZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(12).
           05  MANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANB-PORT-OF-LOADING       PIC X(5).
           05  MANB-LIEN-FLAG             PIC X.
           05  MANB-PORT-OF-DISCHARGE     PIC X(5).
           05  MANB-CANCELLED-FLAG        PIC X.
           05  MANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANB-TREATY-REF            PIC X(12).
           05  MANB-CREATED-TS            PIC X(26).
           05  MANB-EXPIRY-DATE           PIC 9(8).
           05  MANB-EXPIRY-DATE-R REDEFINES MANB-EXPIRY-DATE.
               10  MANB-YYYY  PIC 9(4).
               10  MANB-MM    PIC 99.
               10  MANB-DD    PIC 99.
           05  MANB-EFFECTIVE-DATE        PIC 9(8).
           05  MANB-EFFECTIVE-DATE-R REDEFINES MANB-EFFECTIVE-DATE.
               10  MANB-YYYY  PIC 9(4).
               10  MANB-MM    PIC 99.
               10  MANB-DD    PIC 99.
           05  MANB-FILLER          PIC X(27).
