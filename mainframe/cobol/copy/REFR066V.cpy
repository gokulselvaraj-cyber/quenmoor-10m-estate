      * ==================================================================
      * COPYBOOK : REFR066V - AMER1REINSURANCE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFR066V.
           05  REFR-REC-TYPE        PIC X(2).
           05  REFR-REFERRAL-NO           PIC X(12).
           05  REFR-REINSURANCE-REF       PIC X(16).
           05  REFR-CARGO-CLASS           PIC X(4).
           05  REFR-CONTACT-EMAIL         PIC X(80).
           05  REFR-CURRENCY-CODE         PIC X(3).
           05  REFR-PORT-OF-LOADING       PIC X(5).
           05  REFR-STATUS-CODE           PIC X(3).
           05  REFR-COUNTRY-CODE          PIC X(2).
           05  REFR-CANCELLED-FLAG        PIC X.
           05  REFR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFR-CREATED-BY            PIC X(12).
           05  REFR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFR-FILLER          PIC X(23).
