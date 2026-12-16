      * ==================================================================
      * COPYBOOK : PREB07Z5 - GULF1BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB07Z5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(12).
           05  PREB-CURRENCY-CODE         PIC X(3).
           05  PREB-VOYAGE-REF            PIC X(16).
           05  PREB-PERIL-CODE            PIC X(4).
           05  PREB-VESSEL-NAME           PIC X(40).
           05  PREB-INSURED-NAME          PIC X(60).
           05  PREB-TREATY-REF            PIC X(12).
           05  PREB-COUNTRY-CODE          PIC X(2).
           05  PREB-SETTLEMENT-DATE       PIC 9(8).
           05  PREB-SETTLEMENT-DATE-R REDEFINES PREB-SETTLEMENT-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-FILLER          PIC X(33).
