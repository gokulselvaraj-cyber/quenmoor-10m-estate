      * ==================================================================
      * COPYBOOK : VOYP00SO - EMEA PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP00SO.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(16).
           05  VOYP-EFFECTIVE-DATE        PIC 9(8).
           05  VOYP-EFFECTIVE-DATE-R REDEFINES VOYP-EFFECTIVE-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-BROKER-REF            PIC X(14).
           05  VOYP-PERIL-CODE            PIC X(4).
           05  VOYP-REMARKS               PIC X(120).
           05  VOYP-PORT-OF-LOADING       PIC X(5).
           05  VOYP-CREATED-TS            PIC X(26).
           05  VOYP-SETTLEMENT-DATE       PIC 9(8).
           05  VOYP-SETTLEMENT-DATE-R REDEFINES VOYP-SETTLEMENT-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-FILLER          PIC X(16).
