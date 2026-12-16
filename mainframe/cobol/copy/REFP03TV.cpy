      * ==================================================================
      * COPYBOOK : REFP03TV - GULF PROJECT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFP03TV.
           05  REFP-REC-TYPE        PIC X(2).
           05  REFP-REFERRAL-NO           PIC X(12).
           05  REFP-PROJECT-REF           PIC X(16).
           05  REFP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFP-PORT-OF-LOADING       PIC X(5).
           05  REFP-UPDATED-TS            PIC X(26).
           05  REFP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFP-QUANTITY              PIC S9(9) COMP.
           05  REFP-VESSEL-NAME           PIC X(40).
           05  REFP-INSURED-NAME          PIC X(60).
           05  REFP-EFFECTIVE-DATE        PIC 9(8).
           05  REFP-EFFECTIVE-DATE-R REDEFINES REFP-EFFECTIVE-DATE.
               10  REFP-YYYY  PIC 9(4).
               10  REFP-MM    PIC 99.
               10  REFP-DD    PIC 99.
           05  REFP-APPROVED-FLAG         PIC X.
           05  REFP-CARGO-CLASS           PIC X(4).
           05  REFP-CANCELLED-FLAG        PIC X.
           05  REFP-FILLER          PIC X(35).
