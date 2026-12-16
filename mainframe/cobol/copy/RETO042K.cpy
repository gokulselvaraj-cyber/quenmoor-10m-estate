      * ==================================================================
      * COPYBOOK : RETO042K - BALTIC OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO042K.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(16).
           05  RETO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETO-CARGO-CLASS           PIC X(4).
           05  RETO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETO-EFFECTIVE-DATE        PIC 9(8).
           05  RETO-EFFECTIVE-DATE-R REDEFINES RETO-EFFECTIVE-DATE.
               10  RETO-YYYY  PIC 9(4).
               10  RETO-MM    PIC 99.
               10  RETO-DD    PIC 99.
           05  RETO-CREATED-TS            PIC X(26).
           05  RETO-LIEN-FLAG             PIC X.
           05  RETO-TREATY-REF            PIC X(12).
           05  RETO-PORT-OF-DISCHARGE     PIC X(5).
           05  RETO-LINE-COUNT            PIC S9(9) COMP.
           05  RETO-CREATED-BY            PIC X(12).
           05  RETO-STATUS-CODE           PIC X(3).
           05  RETO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETO-FILLER          PIC X(36).
