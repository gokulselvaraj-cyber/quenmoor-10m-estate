      * ==================================================================
      * COPYBOOK : REFP039V - IBERIA PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP039V.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(16).
           05  REFP-COUNTRY-CODE          PIC X(2).
           05  REFP-LIEN-FLAG             PIC X.
           05  REFP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFP-UPDATED-TS            PIC X(26).
           05  REFP-EFFECTIVE-DATE        PIC 9(8).
           05  REFP-EFFECTIVE-DATE-R REDEFINES REFP-EFFECTIVE-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFP-EXPIRY-DATE           PIC 9(8).
           05  REFP-EXPIRY-DATE-R REDEFINES REFP-EXPIRY-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-CONTACT-EMAIL         PIC X(80).
           05  REFP-FILLER          PIC X(35).
