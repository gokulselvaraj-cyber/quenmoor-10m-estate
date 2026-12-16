      * ==================================================================
      * COPYBOOK : REFP025V - AMER PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP025V.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-INSURED-NAME          PIC X(60).
           05  REFP-SETTLEMENT-DATE       PIC 9(8).
           05  REFP-SETTLEMENT-DATE-R REDEFINES REFP-SETTLEMENT-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-UPDATED-TS            PIC X(26).
           05  REFP-SURVEYOR-REF          PIC X(12).
           05  REFP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFP-CREATED-TS            PIC X(26).
           05  REFP-QUANTITY              PIC S9(9) COMP.
           05  REFP-CONTACT-EMAIL         PIC X(80).
           05  REFP-FILLER          PIC X(35).
