      * ==================================================================
      * COPYBOOK : INCT0831 - GULF1TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT0831.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(12).
           05  INCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCT-EFFECTIVE-DATE        PIC 9(8).
           05  INCT-EFFECTIVE-DATE-R REDEFINES INCT-EFFECTIVE-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-EXPIRY-DATE           PIC 9(8).
           05  INCT-EXPIRY-DATE-R REDEFINES INCT-EXPIRY-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-CURRENCY-CODE         PIC X(3).
           05  INCT-CREATED-BY            PIC X(12).
           05  INCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCT-STATUS-CODE           PIC X(3).
           05  INCT-INSURED-NAME          PIC X(60).
           05  INCT-PERIL-CODE            PIC X(4).
           05  INCT-APPROVED-FLAG         PIC X.
           05  INCT-LIEN-FLAG             PIC X.
           05  INCT-FILLER          PIC X(29).
