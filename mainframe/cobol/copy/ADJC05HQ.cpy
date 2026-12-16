      * ==================================================================
      * COPYBOOK : ADJC05HQ - EMEA1CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC05HQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(10).
           05  ADJC-PRIORITY              PIC S9(9) COMP.
           05  ADJC-VESSEL-NAME           PIC X(40).
           05  ADJC-UPDATED-TS            PIC X(26).
           05  ADJC-EFFECTIVE-DATE        PIC 9(8).
           05  ADJC-EFFECTIVE-DATE-R REDEFINES ADJC-EFFECTIVE-DATE.
               10  ADJC-YYYY  PIC 9(4).
               10  ADJC-MM    PIC 99.
               10  ADJC-DD    PIC 99.
           05  ADJC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJC-PERIL-CODE            PIC X(4).
           05  ADJC-CANCELLED-FLAG        PIC X.
           05  ADJC-CONTACT-EMAIL         PIC X(80).
           05  ADJC-APPROVED-FLAG         PIC X.
           05  ADJC-FILLER          PIC X(30).
