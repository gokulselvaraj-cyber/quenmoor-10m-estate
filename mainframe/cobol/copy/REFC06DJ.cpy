      * ==================================================================
      * COPYBOOK : REFC06DJ - AMER1CARGO REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFC06DJ.
           05  REFC-REC-TYPE        PIC X(2).
           05  REFC-REFERRAL-NO           PIC X(12).
           05  REFC-CARGO-REF             PIC X(16).
           05  REFC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFC-LINE-COUNT            PIC S9(9) COMP.
           05  REFC-CONTACT-EMAIL         PIC X(80).
           05  REFC-PORT-OF-DISCHARGE     PIC X(5).
           05  REFC-PRIORITY              PIC S9(9) COMP.
           05  REFC-EFFECTIVE-DATE        PIC 9(8).
           05  REFC-EFFECTIVE-DATE-R REDEFINES REFC-EFFECTIVE-DATE.
               10  REFC-YYYY  PIC 9(4).
               10  REFC-MM    PIC 99.
               10  REFC-DD    PIC 99.
           05  REFC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFC-LIEN-FLAG             PIC X.
           05  REFC-CANCELLED-FLAG        PIC X.
           05  REFC-FILLER          PIC X(23).
