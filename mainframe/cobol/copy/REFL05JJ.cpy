      * ==================================================================
      * COPYBOOK : REFL05JJ - EMEA1LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL05JJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(12).
           05  REFL-PORT-OF-LOADING       PIC X(5).
           05  REFL-APPROVED-FLAG         PIC X.
           05  REFL-CARGO-CLASS           PIC X(4).
           05  REFL-PRIORITY              PIC S9(9) COMP.
           05  REFL-EFFECTIVE-DATE        PIC 9(8).
           05  REFL-EFFECTIVE-DATE-R REDEFINES REFL-EFFECTIVE-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-SURVEYOR-REF          PIC X(12).
           05  REFL-VOYAGE-REF            PIC X(16).
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFL-PERIL-CODE            PIC X(4).
           05  REFL-CONTACT-EMAIL         PIC X(80).
           05  REFL-FILLER          PIC X(23).
