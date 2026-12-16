      * ==================================================================
      * COPYBOOK : REFM04SV - LEVANT MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM04SV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(10).
           05  REFM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFM-EXPIRY-DATE           PIC 9(8).
           05  REFM-EXPIRY-DATE-R REDEFINES REFM-EXPIRY-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-PORT-OF-DISCHARGE     PIC X(5).
           05  REFM-CONTACT-EMAIL         PIC X(80).
           05  REFM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFM-CURRENCY-CODE         PIC X(3).
           05  REFM-PORT-OF-LOADING       PIC X(5).
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-FILLER          PIC X(23).
