      * ==================================================================
      * COPYBOOK : RESS073J - NORDIC1STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS073J.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(12).
           05  RESS-EFFECTIVE-DATE        PIC 9(8).
           05  RESS-EFFECTIVE-DATE-R REDEFINES RESS-EFFECTIVE-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-LINE-COUNT            PIC S9(9) COMP.
           05  RESS-UPDATED-TS            PIC X(26).
           05  RESS-SURVEYOR-REF          PIC X(12).
           05  RESS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESS-STATUS-CODE           PIC X(3).
           05  RESS-CANCELLED-FLAG        PIC X.
           05  RESS-FILLER          PIC X(23).
