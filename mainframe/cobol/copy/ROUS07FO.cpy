      * ==================================================================
      * COPYBOOK : ROUS07FO - IBERIA1STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS07FO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(16).
           05  ROUS-BROKER-REF            PIC X(14).
           05  ROUS-EXPIRY-DATE           PIC 9(8).
           05  ROUS-EXPIRY-DATE-R REDEFINES ROUS-EXPIRY-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-COUNTRY-CODE          PIC X(2).
           05  ROUS-SETTLEMENT-DATE       PIC 9(8).
           05  ROUS-SETTLEMENT-DATE-R REDEFINES ROUS-SETTLEMENT-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-PERIL-CODE            PIC X(4).
           05  ROUS-UPDATED-TS            PIC X(26).
           05  ROUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUS-INSURED-NAME          PIC X(60).
           05  ROUS-LINE-COUNT            PIC S9(9) COMP.
           05  ROUS-EFFECTIVE-DATE        PIC 9(8).
           05  ROUS-EFFECTIVE-DATE-R REDEFINES ROUS-EFFECTIVE-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-CONTACT-EMAIL         PIC X(80).
           05  ROUS-FILLER          PIC X(28).
