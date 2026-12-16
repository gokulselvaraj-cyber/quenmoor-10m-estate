      * ==================================================================
      * COPYBOOK : RATL02C4 - NORDIC LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL02C4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(12).
           05  RATL-PERIL-CODE            PIC X(4).
           05  RATL-CURRENCY-CODE         PIC X(3).
           05  RATL-CREATED-BY            PIC X(12).
           05  RATL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATL-COUNTRY-CODE          PIC X(2).
           05  RATL-VOYAGE-REF            PIC X(16).
           05  RATL-SURVEYOR-REF          PIC X(12).
           05  RATL-EFFECTIVE-DATE        PIC 9(8).
           05  RATL-EFFECTIVE-DATE-R REDEFINES RATL-EFFECTIVE-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-FILLER          PIC X(20).
