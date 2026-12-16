      * ==================================================================
      * COPYBOOK : REFL04FJ - BALTIC LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL04FJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(12).
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-VESSEL-NAME           PIC X(40).
           05  REFL-LIEN-FLAG             PIC X.
           05  REFL-PORT-OF-DISCHARGE     PIC X(5).
           05  REFL-UPDATED-TS            PIC X(26).
           05  REFL-SETTLEMENT-DATE       PIC 9(8).
           05  REFL-SETTLEMENT-DATE-R REDEFINES REFL-SETTLEMENT-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-CONTACT-EMAIL         PIC X(80).
           05  REFL-FILLER          PIC X(23).
