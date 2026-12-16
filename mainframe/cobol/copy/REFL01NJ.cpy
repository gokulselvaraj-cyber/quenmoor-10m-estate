      * ==================================================================
      * COPYBOOK : REFL01NJ - APAC LIABILITY REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFL01NJ.
           05  REFL-REC-TYPE        PIC X(2).
           05  REFL-REFERRAL-NO           PIC X(12).
           05  REFL-LIABILITY-REF         PIC X(10).
           05  REFL-COUNTRY-CODE          PIC X(2).
           05  REFL-CURRENCY-CODE         PIC X(3).
           05  REFL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFL-BROKER-REF            PIC X(14).
           05  REFL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFL-STATUS-CODE           PIC X(3).
           05  REFL-VESSEL-NAME           PIC X(40).
           05  REFL-CARGO-CLASS           PIC X(4).
           05  REFL-EFFECTIVE-DATE        PIC 9(8).
           05  REFL-EFFECTIVE-DATE-R REDEFINES REFL-EFFECTIVE-DATE.
               10  REFL-YYYY  PIC 9(4).
               10  REFL-MM    PIC 99.
               10  REFL-DD    PIC 99.
           05  REFL-FILLER          PIC X(23).
