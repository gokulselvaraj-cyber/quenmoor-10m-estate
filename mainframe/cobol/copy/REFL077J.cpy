      * ==================================================================
      * COPYBOOK : REFL077J - NORDIC1LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL077J.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(12).
           05  REFL-CREATED-TS            PIC X(26).
           05  REFL-VESSEL-NAME           PIC X(40).
           05  REFL-CARGO-CLASS           PIC X(4).
           05  REFL-CANCELLED-FLAG        PIC X.
           05  REFL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFL-SURVEYOR-REF          PIC X(12).
           05  REFL-VOYAGE-REF            PIC X(16).
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-FILLER          PIC X(23).
