      * ==================================================================
      * COPYBOOK : SLIS02RT - NORDIC STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS02RT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(16).
           05  SLIS-PRIORITY              PIC S9(9) COMP.
           05  SLIS-LINE-COUNT            PIC S9(9) COMP.
           05  SLIS-REMARKS               PIC X(120).
           05  SLIS-EFFECTIVE-DATE        PIC 9(8).
           05  SLIS-EFFECTIVE-DATE-R REDEFINES SLIS-EFFECTIVE-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-PERIL-CODE            PIC X(4).
           05  SLIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIS-LIEN-FLAG             PIC X.
           05  SLIS-UPDATED-TS            PIC X(26).
           05  SLIS-STATUS-CODE           PIC X(3).
           05  SLIS-FILLER          PIC X(33).
