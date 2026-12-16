      * ==================================================================
      * COPYBOOK : REFH06Z7 - NORDIC1HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH06Z7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(10).
           05  REFH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFH-QUANTITY              PIC S9(9) COMP.
           05  REFH-COUNTRY-CODE          PIC X(2).
           05  REFH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFH-PORT-OF-DISCHARGE     PIC X(5).
           05  REFH-CARGO-CLASS           PIC X(4).
           05  REFH-FILLER          PIC X(35).
