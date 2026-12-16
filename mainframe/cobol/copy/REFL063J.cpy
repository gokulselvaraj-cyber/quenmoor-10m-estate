      * ==================================================================
      * COPYBOOK : REFL063J - APAC1LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL063J.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(16).
           05  REFL-EFFECTIVE-DATE        PIC 9(8).
           05  REFL-EFFECTIVE-DATE-R REDEFINES REFL-EFFECTIVE-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-TREATY-REF            PIC X(12).
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFL-CURRENCY-CODE         PIC X(3).
           05  REFL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-CREATED-BY            PIC X(12).
           05  REFL-BROKER-REF            PIC X(14).
           05  REFL-PRIORITY              PIC S9(9) COMP.
           05  REFL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFL-SETTLEMENT-DATE       PIC 9(8).
           05  REFL-SETTLEMENT-DATE-R REDEFINES REFL-SETTLEMENT-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-LINE-COUNT            PIC S9(9) COMP.
           05  REFL-FILLER          PIC X(23).
