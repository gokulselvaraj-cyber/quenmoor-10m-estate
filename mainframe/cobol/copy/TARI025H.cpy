      * ==================================================================
      * COPYBOOK : TARI025H - AMER INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI025H.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(16).
           05  TARI-PORT-OF-DISCHARGE     PIC X(5).
           05  TARI-PORT-OF-LOADING       PIC X(5).
           05  TARI-EXPIRY-DATE           PIC 9(8).
           05  TARI-EXPIRY-DATE-R REDEFINES TARI-EXPIRY-DATE.
               10  TARI-YYYY  PIC 9(4).
               10  TARI-MM    PIC 99.
               10  TARI-DD    PIC 99.
           05  TARI-STATUS-CODE           PIC X(3).
           05  TARI-CREATED-BY            PIC X(12).
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-APPROVED-FLAG         PIC X.
           05  TARI-UPDATED-TS            PIC X(26).
           05  TARI-FILLER          PIC X(21).
