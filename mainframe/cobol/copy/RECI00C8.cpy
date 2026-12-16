      * ==================================================================
      * COPYBOOK : RECI00C8 - INLAND RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI00C8.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECOVERY-NO           PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-CURRENCY-CODE         PIC X(3).
           05  RECI-COUNTRY-CODE          PIC X(2).
           05  RECI-UPDATED-TS            PIC X(26).
           05  RECI-EFFECTIVE-DATE        PIC 9(8).
           05  RECI-EFFECTIVE-DATE-R REDEFINES RECI-EFFECTIVE-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECI-CANCELLED-FLAG        PIC X.
           05  RECI-BROKER-REF            PIC X(14).
           05  RECI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECI-CONTACT-EMAIL         PIC X(80).
           05  RECI-REMARKS               PIC X(120).
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-FILLER          PIC X(24).
