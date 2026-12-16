      * ==================================================================
      * COPYBOOK : REFL02RJ - NORDIC LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL02RJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(10).
           05  REFL-CANCELLED-FLAG        PIC X.
           05  REFL-SURVEYOR-REF          PIC X(12).
           05  REFL-APPROVED-FLAG         PIC X.
           05  REFL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFL-PERIL-CODE            PIC X(4).
           05  REFL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFL-EFFECTIVE-DATE        PIC 9(8).
           05  REFL-EFFECTIVE-DATE-R REDEFINES REFL-EFFECTIVE-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-TREATY-REF            PIC X(12).
           05  REFL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFL-LIEN-FLAG             PIC X.
           05  REFL-CONTACT-EMAIL         PIC X(80).
           05  REFL-FILLER          PIC X(23).
