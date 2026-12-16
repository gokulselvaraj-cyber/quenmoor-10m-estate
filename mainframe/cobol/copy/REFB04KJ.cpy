      * ==================================================================
      * COPYBOOK : REFB04KJ - LEVANT BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB04KJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(12).
           05  REFB-COUNTRY-CODE          PIC X(2).
           05  REFB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFB-LIEN-FLAG             PIC X.
           05  REFB-LINE-COUNT            PIC S9(9) COMP.
           05  REFB-QUANTITY              PIC S9(9) COMP.
           05  REFB-EXPIRY-DATE           PIC 9(8).
           05  REFB-EXPIRY-DATE-R REDEFINES REFB-EXPIRY-DATE.
               10  REFB-YYYY  PIC 9(4).
               10  REFB-MM    PIC 99.
               10  REFB-DD    PIC 99.
           05  REFB-CARGO-CLASS           PIC X(4).
           05  REFB-FILLER          PIC X(35).
