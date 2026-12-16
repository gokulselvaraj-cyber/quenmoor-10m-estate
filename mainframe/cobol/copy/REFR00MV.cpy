      * ==================================================================
      * COPYBOOK : REFR00MV - EMEA REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR00MV.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(12).
           05  REFR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFR-CANCELLED-FLAG        PIC X.
           05  REFR-CARGO-CLASS           PIC X(4).
           05  REFR-APPROVED-FLAG         PIC X.
           05  REFR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFR-SETTLEMENT-DATE       PIC 9(8).
           05  REFR-SETTLEMENT-DATE-R REDEFINES REFR-SETTLEMENT-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-STATUS-CODE           PIC X(3).
           05  REFR-SURVEYOR-REF          PIC X(12).
           05  REFR-EXPIRY-DATE           PIC 9(8).
           05  REFR-EXPIRY-DATE-R REDEFINES REFR-EXPIRY-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-CREATED-BY            PIC X(12).
           05  REFR-VOYAGE-REF            PIC X(16).
           05  REFR-FILLER          PIC X(23).
