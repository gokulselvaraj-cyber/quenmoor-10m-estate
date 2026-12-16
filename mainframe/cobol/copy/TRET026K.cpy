      * ==================================================================
      * COPYBOOK : TRET026K - AMER TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET026K.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(10).
           05  TRET-QUANTITY              PIC S9(9) COMP.
           05  TRET-VESSEL-NAME           PIC X(40).
           05  TRET-INSURED-NAME          PIC X(60).
           05  TRET-EFFECTIVE-DATE        PIC 9(8).
           05  TRET-EFFECTIVE-DATE-R REDEFINES TRET-EFFECTIVE-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-APPROVED-FLAG         PIC X.
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-CANCELLED-FLAG        PIC X.
           05  TRET-PERIL-CODE            PIC X(4).
           05  TRET-PRIORITY              PIC S9(9) COMP.
           05  TRET-CREATED-BY            PIC X(12).
           05  TRET-FILLER          PIC X(36).
