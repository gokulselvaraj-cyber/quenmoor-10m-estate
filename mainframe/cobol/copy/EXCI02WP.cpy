      * ==================================================================
      * COPYBOOK : EXCI02WP - IBERIA INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI02WP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-UPDATED-TS            PIC X(26).
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-LINE-COUNT            PIC S9(9) COMP.
           05  EXCI-QUANTITY              PIC S9(9) COMP.
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-PORT-OF-LOADING       PIC X(5).
           05  EXCI-FILLER          PIC X(17).
