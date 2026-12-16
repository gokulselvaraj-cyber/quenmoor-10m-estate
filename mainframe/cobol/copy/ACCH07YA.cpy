      * ==================================================================
      * COPYBOOK : ACCH07YA - GULF1HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH07YA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-CARGO-CLASS           PIC X(4).
           05  ACCH-CONTACT-EMAIL         PIC X(80).
           05  ACCH-CREATED-BY            PIC X(12).
           05  ACCH-INSURED-NAME          PIC X(60).
           05  ACCH-LIEN-FLAG             PIC X.
           05  ACCH-QUANTITY              PIC S9(9) COMP.
           05  ACCH-PRIORITY              PIC S9(9) COMP.
           05  ACCH-BROKER-REF            PIC X(14).
           05  ACCH-SETTLEMENT-DATE       PIC 9(8).
           05  ACCH-SETTLEMENT-DATE-R REDEFINES ACCH-SETTLEMENT-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-PERIL-CODE            PIC X(4).
           05  ACCH-LINE-COUNT            PIC S9(9) COMP.
           05  ACCH-EXPIRY-DATE           PIC 9(8).
           05  ACCH-EXPIRY-DATE-R REDEFINES ACCH-EXPIRY-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-FILLER          PIC X(26).
