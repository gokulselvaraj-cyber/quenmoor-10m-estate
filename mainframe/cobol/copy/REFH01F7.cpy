      * ==================================================================
      * COPYBOOK : REFH01F7 - APAC HULL REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFH01F7.
           05  REFH-REC-TYPE        PIC X(2).
           05  REFH-REFERRAL-NO           PIC X(12).
           05  REFH-HULL-REF              PIC X(16).
           05  REFH-CONTACT-EMAIL         PIC X(80).
           05  REFH-COUNTRY-CODE          PIC X(2).
           05  REFH-PORT-OF-LOADING       PIC X(5).
           05  REFH-INSURED-NAME          PIC X(60).
           05  REFH-BROKER-REF            PIC X(14).
           05  REFH-TREATY-REF            PIC X(12).
           05  REFH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFH-VOYAGE-REF            PIC X(16).
           05  REFH-EXPIRY-DATE           PIC 9(8).
           05  REFH-EXPIRY-DATE-R REDEFINES REFH-EXPIRY-DATE.
               10  REFH-YYYY  PIC 9(4).
               10  REFH-MM    PIC 99.
               10  REFH-DD    PIC 99.
           05  REFH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFH-FILLER          PIC X(35).
