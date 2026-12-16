      * ==================================================================
      * COPYBOOK : PAYS03C4 - GULF STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS03C4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(10).
           05  PAYS-REMARKS               PIC X(120).
           05  PAYS-EFFECTIVE-DATE        PIC 9(8).
           05  PAYS-EFFECTIVE-DATE-R REDEFINES PAYS-EFFECTIVE-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-CANCELLED-FLAG        PIC X.
           05  PAYS-INSURED-NAME          PIC X(60).
           05  PAYS-LINE-COUNT            PIC S9(9) COMP.
           05  PAYS-STATUS-CODE           PIC X(3).
           05  PAYS-PERIL-CODE            PIC X(4).
           05  PAYS-UPDATED-TS            PIC X(26).
           05  PAYS-FILLER          PIC X(20).
