      * ==================================================================
      * COPYBOOK : PRES062T - APAC1STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES062T.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(16).
           05  PRES-SURVEYOR-REF          PIC X(12).
           05  PRES-QUANTITY              PIC S9(9) COMP.
           05  PRES-LINE-COUNT            PIC S9(9) COMP.
           05  PRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRES-CREATED-BY            PIC X(12).
           05  PRES-SETTLEMENT-DATE       PIC 9(8).
           05  PRES-SETTLEMENT-DATE-R REDEFINES PRES-SETTLEMENT-DATE.
               10  PRES-YYYY  PIC 9(4).
               10  PRES-MM    PIC 99.
               10  PRES-DD    PIC 99.
           05  PRES-CONTACT-EMAIL         PIC X(80).
           05  PRES-CANCELLED-FLAG        PIC X.
           05  PRES-BROKER-REF            PIC X(14).
           05  PRES-INSURED-NAME          PIC X(60).
           05  PRES-APPROVED-FLAG         PIC X.
           05  PRES-FILLER          PIC X(21).
