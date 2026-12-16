      * ==================================================================
      * COPYBOOK : CANO06XI - NORDIC1OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO06XI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(10).
           05  CANO-CONTACT-EMAIL         PIC X(80).
           05  CANO-APPROVED-FLAG         PIC X.
           05  CANO-BROKER-REF            PIC X(14).
           05  CANO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANO-QUANTITY              PIC S9(9) COMP.
           05  CANO-CREATED-TS            PIC X(26).
           05  CANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANO-SURVEYOR-REF          PIC X(12).
           05  CANO-UPDATED-TS            PIC X(26).
           05  CANO-PRIORITY              PIC S9(9) COMP.
           05  CANO-EXPIRY-DATE           PIC 9(8).
           05  CANO-EXPIRY-DATE-R REDEFINES CANO-EXPIRY-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-FILLER          PIC X(22).
