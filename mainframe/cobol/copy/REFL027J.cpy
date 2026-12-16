      * ==================================================================
      * COPYBOOK : REFL027J - AMER LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL027J.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(16).
           05  REFL-CONTACT-EMAIL         PIC X(80).
           05  REFL-CURRENCY-CODE         PIC X(3).
           05  REFL-PORT-OF-DISCHARGE     PIC X(5).
           05  REFL-UPDATED-TS            PIC X(26).
           05  REFL-PORT-OF-LOADING       PIC X(5).
           05  REFL-LIEN-FLAG             PIC X.
           05  REFL-PRIORITY              PIC S9(9) COMP.
           05  REFL-SURVEYOR-REF          PIC X(12).
           05  REFL-PERIL-CODE            PIC X(4).
           05  REFL-INSURED-NAME          PIC X(60).
           05  REFL-FILLER          PIC X(23).
