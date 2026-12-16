      * ==================================================================
      * COPYBOOK : DEPL00FX - LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL00FX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(12).
           05  DEPL-CONTACT-EMAIL         PIC X(80).
           05  DEPL-CURRENCY-CODE         PIC X(3).
           05  DEPL-PORT-OF-LOADING       PIC X(5).
           05  DEPL-PERIL-CODE            PIC X(4).
           05  DEPL-EXPIRY-DATE           PIC 9(8).
           05  DEPL-EXPIRY-DATE-R REDEFINES DEPL-EXPIRY-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-EFFECTIVE-DATE        PIC 9(8).
           05  DEPL-EFFECTIVE-DATE-R REDEFINES DEPL-EFFECTIVE-DATE.
               10  DEPL-YYYY  PIC 9(4).
               10  DEPL-MM    PIC 99.
               10  DEPL-DD    PIC 99.
           05  DEPL-UPDATED-TS            PIC X(26).
           05  DEPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPL-FILLER          PIC X(37).
