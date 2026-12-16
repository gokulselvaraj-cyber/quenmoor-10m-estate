      * ==================================================================
      * COPYBOOK : REFH0337 - IBERIA HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH0337.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(12).
           05  REFH-CANCELLED-FLAG        PIC X.
           05  REFH-CREATED-TS            PIC X(26).
           05  REFH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFH-BROKER-REF            PIC X(14).
           05  REFH-COUNTRY-CODE          PIC X(2).
           05  REFH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFH-APPROVED-FLAG         PIC X.
           05  REFH-EFFECTIVE-DATE        PIC 9(8).
           05  REFH-EFFECTIVE-DATE-R REDEFINES REFH-EFFECTIVE-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-EXPIRY-DATE           PIC 9(8).
           05  REFH-EXPIRY-DATE-R REDEFINES REFH-EXPIRY-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-CURRENCY-CODE         PIC X(3).
           05  REFH-SURVEYOR-REF          PIC X(12).
           05  REFH-FILLER          PIC X(35).
