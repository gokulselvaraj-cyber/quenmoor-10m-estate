      * ==================================================================
      * COPYBOOK : CLAL080D - GULF1LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL080D.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(16).
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-REMARKS               PIC X(120).
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-SETTLEMENT-DATE       PIC 9(8).
           05  CLAL-SETTLEMENT-DATE-R REDEFINES CLAL-SETTLEMENT-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-LINE-COUNT            PIC S9(9) COMP.
           05  CLAL-INSURED-NAME          PIC X(60).
           05  CLAL-EXPIRY-DATE           PIC 9(8).
           05  CLAL-EXPIRY-DATE-R REDEFINES CLAL-EXPIRY-DATE.
               10  CLAL-YYYY  PIC 9(4).
               10  CLAL-MM    PIC 99.
               10  CLAL-DD    PIC 99.
           05  CLAL-FILLER          PIC X(29).
