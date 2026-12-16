      * ==================================================================
      * COPYBOOK : REFL07RJ - IBERIA1LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL07RJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(16).
           05  REFL-REMARKS               PIC X(120).
           05  REFL-BROKER-REF            PIC X(14).
           05  REFL-UPDATED-TS            PIC X(26).
           05  REFL-STATUS-CODE           PIC X(3).
           05  REFL-CREATED-TS            PIC X(26).
           05  REFL-CURRENCY-CODE         PIC X(3).
           05  REFL-CREATED-BY            PIC X(12).
           05  REFL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFL-SURVEYOR-REF          PIC X(12).
           05  REFL-CANCELLED-FLAG        PIC X.
           05  REFL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFL-INSURED-NAME          PIC X(60).
           05  REFL-FILLER          PIC X(23).
