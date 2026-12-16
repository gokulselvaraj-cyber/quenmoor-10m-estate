      * ==================================================================
      * COPYBOOK : TARS04Z5 - LEVANT STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS04Z5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-EFFECTIVE-DATE        PIC 9(8).
           05  TARS-EFFECTIVE-DATE-R REDEFINES TARS-EFFECTIVE-DATE.
               10  TARS-YYYY  PIC 9(4).
               10  TARS-MM    PIC 99.
               10  TARS-DD    PIC 99.
           05  TARS-LINE-COUNT            PIC S9(9) COMP.
           05  TARS-PERIL-CODE            PIC X(4).
           05  TARS-PORT-OF-DISCHARGE     PIC X(5).
           05  TARS-QUANTITY              PIC S9(9) COMP.
           05  TARS-PRIORITY              PIC S9(9) COMP.
           05  TARS-FILLER          PIC X(33).
