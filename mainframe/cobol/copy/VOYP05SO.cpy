      * ==================================================================
      * COPYBOOK : VOYP05SO - APAC1PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP05SO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(12).
           05  VOYP-EFFECTIVE-DATE        PIC 9(8).
           05  VOYP-EFFECTIVE-DATE-R REDEFINES VOYP-EFFECTIVE-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-PORT-OF-LOADING       PIC X(5).
           05  VOYP-VOYAGE-REF            PIC X(16).
           05  VOYP-UPDATED-TS            PIC X(26).
           05  VOYP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYP-STATUS-CODE           PIC X(3).
           05  VOYP-VESSEL-NAME           PIC X(40).
           05  VOYP-CANCELLED-FLAG        PIC X.
           05  VOYP-CREATED-TS            PIC X(26).
           05  VOYP-BROKER-REF            PIC X(14).
           05  VOYP-FILLER          PIC X(16).
