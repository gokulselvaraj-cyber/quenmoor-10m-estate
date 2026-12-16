      * ==================================================================
      * COPYBOOK : TREM02I8 - NORDIC MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM02I8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(10).
           05  TREM-PORT-OF-LOADING       PIC X(5).
           05  TREM-CREATED-TS            PIC X(26).
           05  TREM-COUNTRY-CODE          PIC X(2).
           05  TREM-CURRENCY-CODE         PIC X(3).
           05  TREM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREM-LIEN-FLAG             PIC X.
           05  TREM-PERIL-CODE            PIC X(4).
           05  TREM-EFFECTIVE-DATE        PIC 9(8).
           05  TREM-EFFECTIVE-DATE-R REDEFINES TREM-EFFECTIVE-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-FILLER          PIC X(24).
