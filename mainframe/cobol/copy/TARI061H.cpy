      * ==================================================================
      * COPYBOOK : TARI061H - APAC1INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI061H.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(16).
           05  TARI-EFFECTIVE-DATE        PIC 9(8).
           05  TARI-EFFECTIVE-DATE-R REDEFINES TARI-EFFECTIVE-DATE.
               10  TARI-YYYY  PIC 9(4).
               10  TARI-MM    PIC 99.
               10  TARI-DD    PIC 99.
           05  TARI-LINE-COUNT            PIC S9(9) COMP.
           05  TARI-EXPIRY-DATE           PIC 9(8).
           05  TARI-EXPIRY-DATE-R REDEFINES TARI-EXPIRY-DATE.
               10  TARI-YYYY  PIC 9(4).
               10  TARI-MM    PIC 99.
               10  TARI-DD    PIC 99.
           05  TARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-PORT-OF-DISCHARGE     PIC X(5).
           05  TARI-CREATED-TS            PIC X(26).
           05  TARI-FILLER          PIC X(21).
