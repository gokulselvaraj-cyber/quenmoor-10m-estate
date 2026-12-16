      * ==================================================================
      * COPYBOOK : RETL0628 - APAC1LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL0628.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(10).
           05  RETL-PERIL-CODE            PIC X(4).
           05  RETL-QUANTITY              PIC S9(9) COMP.
           05  RETL-BROKER-REF            PIC X(14).
           05  RETL-PORT-OF-DISCHARGE     PIC X(5).
           05  RETL-UPDATED-TS            PIC X(26).
           05  RETL-CURRENCY-CODE         PIC X(3).
           05  RETL-SETTLEMENT-DATE       PIC 9(8).
           05  RETL-SETTLEMENT-DATE-R REDEFINES RETL-SETTLEMENT-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-VOYAGE-REF            PIC X(16).
           05  RETL-FILLER          PIC X(24).
