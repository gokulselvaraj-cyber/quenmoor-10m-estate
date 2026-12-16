      * ==================================================================
      * COPYBOOK : INSL071Y - NORDIC1LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL071Y.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(12).
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-REMARKS               PIC X(120).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-VESSEL-NAME           PIC X(40).
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-SETTLEMENT-DATE       PIC 9(8).
           05  INSL-SETTLEMENT-DATE-R REDEFINES INSL-SETTLEMENT-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-FILLER          PIC X(38).
