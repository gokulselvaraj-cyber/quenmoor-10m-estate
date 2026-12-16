      * ==================================================================
      * COPYBOOK : EXPM059L - EMEA1MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM059L.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(16).
           05  EXPM-CONTACT-EMAIL         PIC X(80).
           05  EXPM-INSURED-NAME          PIC X(60).
           05  EXPM-BROKER-REF            PIC X(14).
           05  EXPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPM-REMARKS               PIC X(120).
           05  EXPM-CANCELLED-FLAG        PIC X.
           05  EXPM-EXPIRY-DATE           PIC 9(8).
           05  EXPM-EXPIRY-DATE-R REDEFINES EXPM-EXPIRY-DATE.
               10  EXPM-YYYY  PIC 9(4).
               10  EXPM-MM    PIC 99.
               10  EXPM-DD    PIC 99.
           05  EXPM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-PORT-OF-LOADING       PIC X(5).
           05  EXPM-FILLER          PIC X(25).
