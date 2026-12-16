      * ==================================================================
      * COPYBOOK : BINP0674 - AMER1PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP0674.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(10).
           05  BINP-PERIL-CODE            PIC X(4).
           05  BINP-BROKER-REF            PIC X(14).
           05  BINP-APPROVED-FLAG         PIC X.
           05  BINP-CREATED-TS            PIC X(26).
           05  BINP-PRIORITY              PIC S9(9) COMP.
           05  BINP-EFFECTIVE-DATE        PIC 9(8).
           05  BINP-EFFECTIVE-DATE-R REDEFINES BINP-EFFECTIVE-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-STATUS-CODE           PIC X(3).
           05  BINP-FILLER          PIC X(32).
