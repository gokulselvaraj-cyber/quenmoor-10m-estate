      * ==================================================================
      * COPYBOOK : REFB05OJ - APAC1BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB05OJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(10).
           05  REFB-CARGO-CLASS           PIC X(4).
           05  REFB-COUNTRY-CODE          PIC X(2).
           05  REFB-PORT-OF-LOADING       PIC X(5).
           05  REFB-CURRENCY-CODE         PIC X(3).
           05  REFB-QUANTITY              PIC S9(9) COMP.
           05  REFB-INSURED-NAME          PIC X(60).
           05  REFB-CREATED-TS            PIC X(26).
           05  REFB-STATUS-CODE           PIC X(3).
           05  REFB-FILLER          PIC X(35).
