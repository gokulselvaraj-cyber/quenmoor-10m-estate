      * ==================================================================
      * COPYBOOK : REFP04DV - BALTIC PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP04DV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(10).
           05  REFP-CURRENCY-CODE         PIC X(3).
           05  REFP-PERIL-CODE            PIC X(4).
           05  REFP-PORT-OF-DISCHARGE     PIC X(5).
           05  REFP-COUNTRY-CODE          PIC X(2).
           05  REFP-CONTACT-EMAIL         PIC X(80).
           05  REFP-EFFECTIVE-DATE        PIC 9(8).
           05  REFP-EFFECTIVE-DATE-R REDEFINES REFP-EFFECTIVE-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-PORT-OF-LOADING       PIC X(5).
           05  REFP-INSURED-NAME          PIC X(60).
           05  REFP-FILLER          PIC X(35).
