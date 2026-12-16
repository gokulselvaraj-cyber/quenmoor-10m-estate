      * ==================================================================
      * COPYBOOK : DEPS03OL - GULF STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS03OL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(12).
           05  DEPS-QUANTITY              PIC S9(9) COMP.
           05  DEPS-LIEN-FLAG             PIC X.
           05  DEPS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPS-UPDATED-TS            PIC X(26).
           05  DEPS-BROKER-REF            PIC X(14).
           05  DEPS-COUNTRY-CODE          PIC X(2).
           05  DEPS-EFFECTIVE-DATE        PIC 9(8).
           05  DEPS-EFFECTIVE-DATE-R REDEFINES DEPS-EFFECTIVE-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPS-APPROVED-FLAG         PIC X.
           05  DEPS-PERIL-CODE            PIC X(4).
           05  DEPS-FILLER          PIC X(37).
