      * ==================================================================
      * COPYBOOK : REFF0427 - BALTIC FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF0427.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(10).
           05  REFF-CREATED-BY            PIC X(12).
           05  REFF-VOYAGE-REF            PIC X(16).
           05  REFF-PERIL-CODE            PIC X(4).
           05  REFF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFF-REMARKS               PIC X(120).
           05  REFF-EFFECTIVE-DATE        PIC 9(8).
           05  REFF-EFFECTIVE-DATE-R REDEFINES REFF-EFFECTIVE-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-SURVEYOR-REF          PIC X(12).
           05  REFF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFF-STATUS-CODE           PIC X(3).
           05  REFF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFF-FILLER          PIC X(23).
