      * ==================================================================
      * COPYBOOK : RESS06JJ - AMER1STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS06JJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(10).
           05  RESS-CANCELLED-FLAG        PIC X.
           05  RESS-QUANTITY              PIC S9(9) COMP.
           05  RESS-SURVEYOR-REF          PIC X(12).
           05  RESS-INSURED-NAME          PIC X(60).
           05  RESS-EXPIRY-DATE           PIC 9(8).
           05  RESS-EXPIRY-DATE-R REDEFINES RESS-EXPIRY-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-BROKER-REF            PIC X(14).
           05  RESS-PERIL-CODE            PIC X(4).
           05  RESS-REMARKS               PIC X(120).
           05  RESS-LIEN-FLAG             PIC X.
           05  RESS-FILLER          PIC X(23).
