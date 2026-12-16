      * ==================================================================
      * COPYBOOK : REFL00JJ - LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL00JJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(16).
           05  REFL-PERIL-CODE            PIC X(4).
           05  REFL-LIEN-FLAG             PIC X.
           05  REFL-PORT-OF-DISCHARGE     PIC X(5).
           05  REFL-SURVEYOR-REF          PIC X(12).
           05  REFL-LINE-COUNT            PIC S9(9) COMP.
           05  REFL-TREATY-REF            PIC X(12).
           05  REFL-EXPIRY-DATE           PIC 9(8).
           05  REFL-EXPIRY-DATE-R REDEFINES REFL-EXPIRY-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-QUANTITY              PIC S9(9) COMP.
           05  REFL-PORT-OF-LOADING       PIC X(5).
           05  REFL-FILLER          PIC X(23).
