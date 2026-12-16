      * ==================================================================
      * COPYBOOK : EXCR06H1 - AMER1REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR06H1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(10).
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-EXPIRY-DATE           PIC 9(8).
           05  EXCR-EXPIRY-DATE-R REDEFINES EXCR-EXPIRY-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-CURRENCY-CODE         PIC X(3).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCR-SURVEYOR-REF          PIC X(12).
           05  EXCR-SETTLEMENT-DATE       PIC 9(8).
           05  EXCR-SETTLEMENT-DATE-R REDEFINES EXCR-SETTLEMENT-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-FILLER          PIC X(29).
