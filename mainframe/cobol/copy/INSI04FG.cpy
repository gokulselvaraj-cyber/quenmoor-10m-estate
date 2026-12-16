      * ==================================================================
      * COPYBOOK : INSI04FG - BALTIC INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI04FG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-LIEN-FLAG             PIC X.
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-PERIL-CODE            PIC X(4).
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-FILLER          PIC X(20).
