      * ==================================================================
      * COPYBOOK : TRES05XK - APAC1STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES05XK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(16).
           05  TRES-PORT-OF-DISCHARGE     PIC X(5).
           05  TRES-CURRENCY-CODE         PIC X(3).
           05  TRES-REMARKS               PIC X(120).
           05  TRES-INSURED-NAME          PIC X(60).
           05  TRES-SETTLEMENT-DATE       PIC 9(8).
           05  TRES-SETTLEMENT-DATE-R REDEFINES TRES-SETTLEMENT-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-COUNTRY-CODE          PIC X(2).
           05  TRES-CARGO-CLASS           PIC X(4).
           05  TRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TRES-UPDATED-TS            PIC X(26).
           05  TRES-FILLER          PIC X(24).
