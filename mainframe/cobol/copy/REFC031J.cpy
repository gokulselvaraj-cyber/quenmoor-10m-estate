      * ==================================================================
      * COPYBOOK : REFC031J - IBERIA CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC031J.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(12).
           05  REFC-COUNTRY-CODE          PIC X(2).
           05  REFC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFC-CONTACT-EMAIL         PIC X(80).
           05  REFC-PERIL-CODE            PIC X(4).
           05  REFC-TREATY-REF            PIC X(12).
           05  REFC-APPROVED-FLAG         PIC X.
           05  REFC-PORT-OF-DISCHARGE     PIC X(5).
           05  REFC-FILLER          PIC X(23).
