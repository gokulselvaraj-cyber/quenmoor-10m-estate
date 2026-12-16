      * ==================================================================
      * COPYBOOK : REFF02E7 - NORDIC FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF02E7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(16).
           05  REFF-CREATED-BY            PIC X(12).
           05  REFF-BROKER-REF            PIC X(14).
           05  REFF-REMARKS               PIC X(120).
           05  REFF-SETTLEMENT-DATE       PIC 9(8).
           05  REFF-SETTLEMENT-DATE-R REDEFINES REFF-SETTLEMENT-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-QUANTITY              PIC S9(9) COMP.
           05  REFF-PRIORITY              PIC S9(9) COMP.
           05  REFF-LINE-COUNT            PIC S9(9) COMP.
           05  REFF-FILLER          PIC X(23).
