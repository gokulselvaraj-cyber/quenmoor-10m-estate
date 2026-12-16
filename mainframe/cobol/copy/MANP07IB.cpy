      * ==================================================================
      * COPYBOOK : MANP07IB - IBERIA1PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP07IB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(10).
           05  MANP-SETTLEMENT-DATE       PIC 9(8).
           05  MANP-SETTLEMENT-DATE-R REDEFINES MANP-SETTLEMENT-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANP-PERIL-CODE            PIC X(4).
           05  MANP-EFFECTIVE-DATE        PIC 9(8).
           05  MANP-EFFECTIVE-DATE-R REDEFINES MANP-EFFECTIVE-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-APPROVED-FLAG         PIC X.
           05  MANP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-INSURED-NAME          PIC X(60).
           05  MANP-SURVEYOR-REF          PIC X(12).
           05  MANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANP-COUNTRY-CODE          PIC X(2).
           05  MANP-FILLER          PIC X(27).
