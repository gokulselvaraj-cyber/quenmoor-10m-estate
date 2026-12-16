      * ==================================================================
      * COPYBOOK : SALI06YL - NORDIC1INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI06YL.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(12).
           05  SALI-PORT-OF-LOADING       PIC X(5).
           05  SALI-CREATED-BY            PIC X(12).
           05  SALI-QUANTITY              PIC S9(9) COMP.
           05  SALI-COUNTRY-CODE          PIC X(2).
           05  SALI-CURRENCY-CODE         PIC X(3).
           05  SALI-CARGO-CLASS           PIC X(4).
           05  SALI-EFFECTIVE-DATE        PIC 9(8).
           05  SALI-EFFECTIVE-DATE-R REDEFINES SALI-EFFECTIVE-DATE.
               10  SALI-YYYY  PIC 9(4).
               10  SALI-MM    PIC 99.
               10  SALI-DD    PIC 99.
           05  SALI-PORT-OF-DISCHARGE     PIC X(5).
           05  SALI-STATUS-CODE           PIC X(3).
           05  SALI-FILLER          PIC X(37).
