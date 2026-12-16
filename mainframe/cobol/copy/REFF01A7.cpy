      * ==================================================================
      * COPYBOOK : REFF01A7 - APAC FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF01A7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(10).
           05  REFF-UPDATED-TS            PIC X(26).
           05  REFF-CURRENCY-CODE         PIC X(3).
           05  REFF-PRIORITY              PIC S9(9) COMP.
           05  REFF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFF-EXPIRY-DATE           PIC 9(8).
           05  REFF-EXPIRY-DATE-R REDEFINES REFF-EXPIRY-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-EFFECTIVE-DATE        PIC 9(8).
           05  REFF-EFFECTIVE-DATE-R REDEFINES REFF-EFFECTIVE-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-STATUS-CODE           PIC X(3).
           05  REFF-FILLER          PIC X(23).
