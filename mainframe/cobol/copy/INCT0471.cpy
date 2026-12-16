      * ==================================================================
      * COPYBOOK : INCT0471 - BALTIC TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT0471.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(10).
           05  INCT-CURRENCY-CODE         PIC X(3).
           05  INCT-PERIL-CODE            PIC X(4).
           05  INCT-LINE-COUNT            PIC S9(9) COMP.
           05  INCT-STATUS-CODE           PIC X(3).
           05  INCT-EFFECTIVE-DATE        PIC 9(8).
           05  INCT-EFFECTIVE-DATE-R REDEFINES INCT-EFFECTIVE-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-VESSEL-NAME           PIC X(40).
           05  INCT-CANCELLED-FLAG        PIC X.
           05  INCT-LIEN-FLAG             PIC X.
           05  INCT-COUNTRY-CODE          PIC X(2).
           05  INCT-UPDATED-TS            PIC X(26).
           05  INCT-FILLER          PIC X(29).
