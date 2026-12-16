      * ==================================================================
      * COPYBOOK : REFP01LV - APAC PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP01LV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(16).
           05  REFP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFP-CURRENCY-CODE         PIC X(3).
           05  REFP-PORT-OF-DISCHARGE     PIC X(5).
           05  REFP-EFFECTIVE-DATE        PIC 9(8).
           05  REFP-EFFECTIVE-DATE-R REDEFINES REFP-EFFECTIVE-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-CARGO-CLASS           PIC X(4).
           05  REFP-CONTACT-EMAIL         PIC X(80).
           05  REFP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFP-TREATY-REF            PIC X(12).
           05  REFP-LINE-COUNT            PIC S9(9) COMP.
           05  REFP-EXPIRY-DATE           PIC 9(8).
           05  REFP-EXPIRY-DATE-R REDEFINES REFP-EXPIRY-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-REMARKS               PIC X(120).
           05  REFP-FILLER          PIC X(35).
