      * ==================================================================
      * COPYBOOK : REFT0017 - TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT0017.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(16).
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-LINE-COUNT            PIC S9(9) COMP.
           05  REFT-SETTLEMENT-DATE       PIC 9(8).
           05  REFT-SETTLEMENT-DATE-R REDEFINES REFT-SETTLEMENT-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-CURRENCY-CODE         PIC X(3).
           05  REFT-LIEN-FLAG             PIC X.
           05  REFT-UPDATED-TS            PIC X(26).
           05  REFT-APPROVED-FLAG         PIC X.
           05  REFT-CARGO-CLASS           PIC X(4).
           05  REFT-VOYAGE-REF            PIC X(16).
           05  REFT-PRIORITY              PIC S9(9) COMP.
           05  REFT-COUNTRY-CODE          PIC X(2).
           05  REFT-FILLER          PIC X(35).
