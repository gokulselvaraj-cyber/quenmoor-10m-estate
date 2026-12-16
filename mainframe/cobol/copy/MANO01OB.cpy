      * ==================================================================
      * COPYBOOK : MANO01OB - AMER OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO01OB.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(12).
           05  MANO-EFFECTIVE-DATE        PIC 9(8).
           05  MANO-EFFECTIVE-DATE-R REDEFINES MANO-EFFECTIVE-DATE.
               10  MANO-YYYY  PIC 9(4).
               10  MANO-MM    PIC 99.
               10  MANO-DD    PIC 99.
           05  MANO-BROKER-REF            PIC X(14).
           05  MANO-VOYAGE-REF            PIC X(16).
           05  MANO-CURRENCY-CODE         PIC X(3).
           05  MANO-CONTACT-EMAIL         PIC X(80).
           05  MANO-COUNTRY-CODE          PIC X(2).
           05  MANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANO-EXPIRY-DATE           PIC 9(8).
           05  MANO-EXPIRY-DATE-R REDEFINES MANO-EXPIRY-DATE.
               10  MANO-YYYY  PIC 9(4).
               10  MANO-MM    PIC 99.
               10  MANO-DD    PIC 99.
           05  MANO-CANCELLED-FLAG        PIC X.
           05  MANO-FILLER          PIC X(27).
