      * ==================================================================
      * COPYBOOK : INSO03YA - BALTIC OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO03YA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-PORT-OF-DISCHARGE     PIC X(5).
           05  INSO-CANCELLED-FLAG        PIC X.
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-COUNTRY-CODE          PIC X(2).
           05  INSO-VOYAGE-REF            PIC X(16).
           05  INSO-REMARKS               PIC X(120).
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-FILLER          PIC X(26).
