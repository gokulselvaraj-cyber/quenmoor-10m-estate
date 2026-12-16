      * ==================================================================
      * COPYBOOK : REFR07UV - GULF1REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR07UV.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(16).
           05  REFR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFR-REMARKS               PIC X(120).
           05  REFR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFR-SETTLEMENT-DATE       PIC 9(8).
           05  REFR-SETTLEMENT-DATE-R REDEFINES REFR-SETTLEMENT-DATE.
               10  REFR-YYYY  PIC 9(4).
               10  REFR-MM    PIC 99.
               10  REFR-DD    PIC 99.
           05  REFR-VESSEL-NAME           PIC X(40).
           05  REFR-CARGO-CLASS           PIC X(4).
           05  REFR-CREATED-TS            PIC X(26).
           05  REFR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFR-COUNTRY-CODE          PIC X(2).
           05  REFR-FILLER          PIC X(23).
