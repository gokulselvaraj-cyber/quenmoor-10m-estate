      * ==================================================================
      * COPYBOOK : ROUS02FO - NORDIC STORAGE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUS02FO.
           05  ROUS-REC-TYPE        PIC X(2).
           05  ROUS-ROUTE-NO              PIC X(12).
           05  ROUS-STORAGE-REF           PIC X(16).
           05  ROUS-PERIL-CODE            PIC X(4).
           05  ROUS-SETTLEMENT-DATE       PIC 9(8).
           05  ROUS-SETTLEMENT-DATE-R REDEFINES ROUS-SETTLEMENT-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-SURVEYOR-REF          PIC X(12).
           05  ROUS-LIEN-FLAG             PIC X.
           05  ROUS-CREATED-TS            PIC X(26).
           05  ROUS-STATUS-CODE           PIC X(3).
           05  ROUS-INSURED-NAME          PIC X(60).
           05  ROUS-EXPIRY-DATE           PIC 9(8).
           05  ROUS-EXPIRY-DATE-R REDEFINES ROUS-EXPIRY-DATE.
               10  ROUS-YYYY  PIC 9(4).
               10  ROUS-MM    PIC 99.
               10  ROUS-DD    PIC 99.
           05  ROUS-FILLER          PIC X(28).
