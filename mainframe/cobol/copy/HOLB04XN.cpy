      * ==================================================================
      * COPYBOOK : HOLB04XN - LEVANT BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB04XN.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-INSURED-NAME          PIC X(60).
           05  HOLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLB-LINE-COUNT            PIC S9(9) COMP.
           05  HOLB-VESSEL-NAME           PIC X(40).
           05  HOLB-EFFECTIVE-DATE        PIC 9(8).
           05  HOLB-EFFECTIVE-DATE-R REDEFINES HOLB-EFFECTIVE-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-EXPIRY-DATE           PIC 9(8).
           05  HOLB-EXPIRY-DATE-R REDEFINES HOLB-EXPIRY-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-SURVEYOR-REF          PIC X(12).
           05  HOLB-CREATED-TS            PIC X(26).
           05  HOLB-SETTLEMENT-DATE       PIC 9(8).
           05  HOLB-SETTLEMENT-DATE-R REDEFINES HOLB-SETTLEMENT-DATE.
               10  HOLB-YYYY  PIC 9(4).
               10  HOLB-MM    PIC 99.
               10  HOLB-DD    PIC 99.
           05  HOLB-CREATED-BY            PIC X(12).
           05  HOLB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLB-TREATY-REF            PIC X(12).
           05  HOLB-FILLER          PIC X(27).
