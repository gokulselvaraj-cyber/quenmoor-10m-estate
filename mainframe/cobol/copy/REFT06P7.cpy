      * ==================================================================
      * COPYBOOK : REFT06P7 - NORDIC1TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT06P7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(10).
           05  REFT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-TREATY-REF            PIC X(12).
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-CURRENCY-CODE         PIC X(3).
           05  REFT-CANCELLED-FLAG        PIC X.
           05  REFT-SURVEYOR-REF          PIC X(12).
           05  REFT-LIEN-FLAG             PIC X.
           05  REFT-PERIL-CODE            PIC X(4).
           05  REFT-FILLER          PIC X(35).
