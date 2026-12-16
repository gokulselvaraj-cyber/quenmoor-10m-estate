      * ==================================================================
      * COPYBOOK : INVH038R - IBERIA HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH038R.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(12).
           05  INVH-COUNTRY-CODE          PIC X(2).
           05  INVH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-CANCELLED-FLAG        PIC X.
           05  INVH-REMARKS               PIC X(120).
           05  INVH-EFFECTIVE-DATE        PIC 9(8).
           05  INVH-EFFECTIVE-DATE-R REDEFINES INVH-EFFECTIVE-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-EXPIRY-DATE           PIC 9(8).
           05  INVH-EXPIRY-DATE-R REDEFINES INVH-EXPIRY-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-INSURED-NAME          PIC X(60).
           05  INVH-PERIL-CODE            PIC X(4).
           05  INVH-FILLER          PIC X(19).
