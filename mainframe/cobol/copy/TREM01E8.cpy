      * ==================================================================
      * COPYBOOK : TREM01E8 - APAC MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM01E8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(16).
           05  TREM-COUNTRY-CODE          PIC X(2).
           05  TREM-PERIL-CODE            PIC X(4).
           05  TREM-CURRENCY-CODE         PIC X(3).
           05  TREM-STATUS-CODE           PIC X(3).
           05  TREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREM-REMARKS               PIC X(120).
           05  TREM-LIEN-FLAG             PIC X.
           05  TREM-FILLER          PIC X(24).
