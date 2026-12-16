      * ==================================================================
      * COPYBOOK : REFP04XV - LEVANT PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP04XV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-VESSEL-NAME           PIC X(40).
           05  REFP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFP-EXPIRY-DATE           PIC 9(8).
           05  REFP-EXPIRY-DATE-R REDEFINES REFP-EXPIRY-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-CARGO-CLASS           PIC X(4).
           05  REFP-LIEN-FLAG             PIC X.
           05  REFP-UPDATED-TS            PIC X(26).
           05  REFP-SURVEYOR-REF          PIC X(12).
           05  REFP-CURRENCY-CODE         PIC X(3).
           05  REFP-FILLER          PIC X(35).
