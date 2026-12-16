      * ==================================================================
      * COPYBOOK : EXCO05I1 - EMEA1OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO05I1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(12).
           05  EXCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCO-UPDATED-TS            PIC X(26).
           05  EXCO-QUANTITY              PIC S9(9) COMP.
           05  EXCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-LINE-COUNT            PIC S9(9) COMP.
           05  EXCO-SETTLEMENT-DATE       PIC 9(8).
           05  EXCO-SETTLEMENT-DATE-R REDEFINES EXCO-SETTLEMENT-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-EXPIRY-DATE           PIC 9(8).
           05  EXCO-EXPIRY-DATE-R REDEFINES EXCO-EXPIRY-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCO-SURVEYOR-REF          PIC X(12).
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-FILLER          PIC X(17).
