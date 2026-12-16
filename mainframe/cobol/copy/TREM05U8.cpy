      * ==================================================================
      * COPYBOOK : TREM05U8 - APAC1MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM05U8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(10).
           05  TREM-QUANTITY              PIC S9(9) COMP.
           05  TREM-CREATED-BY            PIC X(12).
           05  TREM-COUNTRY-CODE          PIC X(2).
           05  TREM-EFFECTIVE-DATE        PIC 9(8).
           05  TREM-EFFECTIVE-DATE-R REDEFINES TREM-EFFECTIVE-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-STATUS-CODE           PIC X(3).
           05  TREM-LINE-COUNT            PIC S9(9) COMP.
           05  TREM-PERIL-CODE            PIC X(4).
           05  TREM-PRIORITY              PIC S9(9) COMP.
           05  TREM-PORT-OF-DISCHARGE     PIC X(5).
           05  TREM-FILLER          PIC X(24).
