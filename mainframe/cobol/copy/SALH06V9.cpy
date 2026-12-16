      * ==================================================================
      * COPYBOOK : SALH06V9 - NORDIC1HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH06V9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(16).
           05  SALH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALH-COUNTRY-CODE          PIC X(2).
           05  SALH-PORT-OF-DISCHARGE     PIC X(5).
           05  SALH-INSURED-NAME          PIC X(60).
           05  SALH-EXPIRY-DATE           PIC 9(8).
           05  SALH-EXPIRY-DATE-R REDEFINES SALH-EXPIRY-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-CURRENCY-CODE         PIC X(3).
           05  SALH-PRIORITY              PIC S9(9) COMP.
           05  SALH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALH-FILLER          PIC X(37).
