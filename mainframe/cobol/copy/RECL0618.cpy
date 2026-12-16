      * ==================================================================
      * COPYBOOK : RECL0618 - APAC1LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL0618.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-PRIORITY              PIC S9(9) COMP.
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-SURVEYOR-REF          PIC X(12).
           05  RECL-INSURED-NAME          PIC X(60).
           05  RECL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECL-SETTLEMENT-DATE       PIC 9(8).
           05  RECL-SETTLEMENT-DATE-R REDEFINES RECL-SETTLEMENT-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-CONTACT-EMAIL         PIC X(80).
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-FILLER          PIC X(36).
