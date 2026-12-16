      * ==================================================================
      * COPYBOOK : RECF00JZ - FLEET RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF00JZ.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECONCILIATION-NO     PIC X(12).
           05  RECF-FLEET-REF             PIC X(10).
           05  RECF-EFFECTIVE-DATE        PIC 9(8).
           05  RECF-EFFECTIVE-DATE-R REDEFINES RECF-EFFECTIVE-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-EXPIRY-DATE           PIC 9(8).
           05  RECF-EXPIRY-DATE-R REDEFINES RECF-EXPIRY-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-CREATED-TS            PIC X(26).
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-FILLER          PIC X(39).
