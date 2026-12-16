      * ==================================================================
      * COPYBOOK : TREL024W - AMER LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL024W.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(12).
           05  TREL-BROKER-REF            PIC X(14).
           05  TREL-CREATED-BY            PIC X(12).
           05  TREL-CREATED-TS            PIC X(26).
           05  TREL-VOYAGE-REF            PIC X(16).
           05  TREL-EXPIRY-DATE           PIC 9(8).
           05  TREL-EXPIRY-DATE-R REDEFINES TREL-EXPIRY-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-PRIORITY              PIC S9(9) COMP.
           05  TREL-EFFECTIVE-DATE        PIC 9(8).
           05  TREL-EFFECTIVE-DATE-R REDEFINES TREL-EFFECTIVE-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-FILLER          PIC X(24).
