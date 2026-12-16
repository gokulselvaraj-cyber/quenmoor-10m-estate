      * ==================================================================
      * COPYBOOK : INCL081D - GULF1LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL081D.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(16).
           05  INCL-VOYAGE-REF            PIC X(16).
           05  INCL-PERIL-CODE            PIC X(4).
           05  INCL-REMARKS               PIC X(120).
           05  INCL-PORT-OF-LOADING       PIC X(5).
           05  INCL-QUANTITY              PIC S9(9) COMP.
           05  INCL-BROKER-REF            PIC X(14).
           05  INCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCL-COUNTRY-CODE          PIC X(2).
           05  INCL-EXPIRY-DATE           PIC 9(8).
           05  INCL-EXPIRY-DATE-R REDEFINES INCL-EXPIRY-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-APPROVED-FLAG         PIC X.
           05  INCL-FILLER          PIC X(17).
