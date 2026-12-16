      * ==================================================================
      * COPYBOOK : REFL04ZJ - LEVANT LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL04ZJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(12).
           05  REFL-CANCELLED-FLAG        PIC X.
           05  REFL-INSURED-NAME          PIC X(60).
           05  REFL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFL-CREATED-BY            PIC X(12).
           05  REFL-COUNTRY-CODE          PIC X(2).
           05  REFL-APPROVED-FLAG         PIC X.
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-PORT-OF-LOADING       PIC X(5).
           05  REFL-REMARKS               PIC X(120).
           05  REFL-FILLER          PIC X(23).
