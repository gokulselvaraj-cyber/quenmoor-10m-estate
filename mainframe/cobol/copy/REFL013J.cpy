      * ==================================================================
      * COPYBOOK : REFL013J - EMEA LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL013J.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(12).
           05  REFL-INSURED-NAME          PIC X(60).
           05  REFL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFL-PORT-OF-DISCHARGE     PIC X(5).
           05  REFL-SETTLEMENT-DATE       PIC 9(8).
           05  REFL-SETTLEMENT-DATE-R REDEFINES REFL-SETTLEMENT-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-CANCELLED-FLAG        PIC X.
           05  REFL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFL-VOYAGE-REF            PIC X(16).
           05  REFL-UPDATED-TS            PIC X(26).
           05  REFL-LIEN-FLAG             PIC X.
           05  REFL-EFFECTIVE-DATE        PIC 9(8).
           05  REFL-EFFECTIVE-DATE-R REDEFINES REFL-EFFECTIVE-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-CREATED-TS            PIC X(26).
           05  REFL-FILLER          PIC X(23).
