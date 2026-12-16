      * ==================================================================
      * COPYBOOK : SETT043R - BALTIC TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT043R.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(12).
           05  SETT-BROKER-REF            PIC X(14).
           05  SETT-EFFECTIVE-DATE        PIC 9(8).
           05  SETT-EFFECTIVE-DATE-R REDEFINES SETT-EFFECTIVE-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-PRIORITY              PIC S9(9) COMP.
           05  SETT-REMARKS               PIC X(120).
           05  SETT-LIEN-FLAG             PIC X.
           05  SETT-PORT-OF-DISCHARGE     PIC X(5).
           05  SETT-COUNTRY-CODE          PIC X(2).
           05  SETT-TREATY-REF            PIC X(12).
           05  SETT-FILLER          PIC X(31).
