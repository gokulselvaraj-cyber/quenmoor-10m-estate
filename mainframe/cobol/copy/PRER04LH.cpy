      * ==================================================================
      * COPYBOOK : PRER04LH - LEVANT REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER04LH.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(10).
           05  PRER-SURVEYOR-REF          PIC X(12).
           05  PRER-LINE-COUNT            PIC S9(9) COMP.
           05  PRER-SETTLEMENT-DATE       PIC 9(8).
           05  PRER-SETTLEMENT-DATE-R REDEFINES PRER-SETTLEMENT-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRER-EXPIRY-DATE           PIC 9(8).
           05  PRER-EXPIRY-DATE-R REDEFINES PRER-EXPIRY-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-CANCELLED-FLAG        PIC X.
           05  PRER-COUNTRY-CODE          PIC X(2).
           05  PRER-STATUS-CODE           PIC X(3).
           05  PRER-EFFECTIVE-DATE        PIC 9(8).
           05  PRER-EFFECTIVE-DATE-R REDEFINES PRER-EFFECTIVE-DATE.
               10  PRER-YYYY  PIC 9(4).
               10  PRER-MM    PIC 99.
               10  PRER-DD    PIC 99.
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-APPROVED-FLAG         PIC X.
           05  PRER-FILLER          PIC X(21).
