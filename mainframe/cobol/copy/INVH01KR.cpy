      * ==================================================================
      * COPYBOOK : INVH01KR - APAC HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH01KR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(16).
           05  INVH-EXPIRY-DATE           PIC 9(8).
           05  INVH-EXPIRY-DATE-R REDEFINES INVH-EXPIRY-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-CURRENCY-CODE         PIC X(3).
           05  INVH-INSURED-NAME          PIC X(60).
           05  INVH-VESSEL-NAME           PIC X(40).
           05  INVH-REMARKS               PIC X(120).
           05  INVH-CANCELLED-FLAG        PIC X.
           05  INVH-LINE-COUNT            PIC S9(9) COMP.
           05  INVH-FILLER          PIC X(19).
