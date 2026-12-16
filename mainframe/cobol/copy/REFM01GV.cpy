      * ==================================================================
      * COPYBOOK : REFM01GV - APAC MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM01GV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(12).
           05  REFM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFM-CONTACT-EMAIL         PIC X(80).
           05  REFM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFM-PERIL-CODE            PIC X(4).
           05  REFM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-COUNTRY-CODE          PIC X(2).
           05  REFM-REMARKS               PIC X(120).
           05  REFM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFM-EFFECTIVE-DATE        PIC 9(8).
           05  REFM-EFFECTIVE-DATE-R REDEFINES REFM-EFFECTIVE-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-FILLER          PIC X(23).
