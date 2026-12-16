      * ==================================================================
      * COPYBOOK : TRER0288 - NORDIC REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER0288.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(10).
           05  TRER-CREATED-BY            PIC X(12).
           05  TRER-INSURED-NAME          PIC X(60).
           05  TRER-CREATED-TS            PIC X(26).
           05  TRER-COUNTRY-CODE          PIC X(2).
           05  TRER-STATUS-CODE           PIC X(3).
           05  TRER-REMARKS               PIC X(120).
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-EXPIRY-DATE           PIC 9(8).
           05  TRER-EXPIRY-DATE-R REDEFINES TRER-EXPIRY-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-SETTLEMENT-DATE       PIC 9(8).
           05  TRER-SETTLEMENT-DATE-R REDEFINES TRER-SETTLEMENT-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-CANCELLED-FLAG        PIC X.
           05  TRER-FILLER          PIC X(24).
