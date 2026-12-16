      * ==================================================================
      * COPYBOOK : RENF05TH - APAC1FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF05TH.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(12).
           05  RENF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENF-PERIL-CODE            PIC X(4).
           05  RENF-APPROVED-FLAG         PIC X.
           05  RENF-LINE-COUNT            PIC S9(9) COMP.
           05  RENF-CARGO-CLASS           PIC X(4).
           05  RENF-BROKER-REF            PIC X(14).
           05  RENF-SETTLEMENT-DATE       PIC 9(8).
           05  RENF-SETTLEMENT-DATE-R REDEFINES RENF-SETTLEMENT-DATE.
               10  RENF-YYYY  PIC 9(4).
               10  RENF-MM    PIC 99.
               10  RENF-DD    PIC 99.
           05  RENF-PRIORITY              PIC S9(9) COMP.
           05  RENF-CREATED-BY            PIC X(12).
           05  RENF-FILLER          PIC X(21).
