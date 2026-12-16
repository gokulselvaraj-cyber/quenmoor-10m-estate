      * ==================================================================
      * COPYBOOK : TARS0775 - NORDIC1STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS0775.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-PRIORITY              PIC S9(9) COMP.
           05  TARS-VESSEL-NAME           PIC X(40).
           05  TARS-QUANTITY              PIC S9(9) COMP.
           05  TARS-EXPIRY-DATE           PIC 9(8).
           05  TARS-EXPIRY-DATE-R REDEFINES TARS-EXPIRY-DATE.
               10  TARS-YYYY  PIC 9(4).
               10  TARS-MM    PIC 99.
               10  TARS-DD    PIC 99.
           05  TARS-SURVEYOR-REF          PIC X(12).
           05  TARS-REMARKS               PIC X(120).
           05  TARS-COUNTRY-CODE          PIC X(2).
           05  TARS-FILLER          PIC X(33).
