      * ==================================================================
      * COPYBOOK : TREB03XW - BALTIC BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB03XW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(12).
           05  TREB-LIEN-FLAG             PIC X.
           05  TREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREB-LINE-COUNT            PIC S9(9) COMP.
           05  TREB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREB-VOYAGE-REF            PIC X(16).
           05  TREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREB-STATUS-CODE           PIC X(3).
           05  TREB-CREATED-TS            PIC X(26).
           05  TREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREB-EFFECTIVE-DATE        PIC 9(8).
           05  TREB-EFFECTIVE-DATE-R REDEFINES TREB-EFFECTIVE-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-FILLER          PIC X(36).
