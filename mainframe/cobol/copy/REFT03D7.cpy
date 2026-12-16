      * ==================================================================
      * COPYBOOK : REFT03D7 - GULF TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT03D7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(16).
           05  REFT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-COUNTRY-CODE          PIC X(2).
           05  REFT-PERIL-CODE            PIC X(4).
           05  REFT-APPROVED-FLAG         PIC X.
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-LINE-COUNT            PIC S9(9) COMP.
           05  REFT-VOYAGE-REF            PIC X(16).
           05  REFT-CREATED-BY            PIC X(12).
           05  REFT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFT-SURVEYOR-REF          PIC X(12).
           05  REFT-FILLER          PIC X(35).
