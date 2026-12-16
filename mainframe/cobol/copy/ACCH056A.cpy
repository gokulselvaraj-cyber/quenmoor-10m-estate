      * ==================================================================
      * COPYBOOK : ACCH056A - EMEA1HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH056A.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-CONTACT-EMAIL         PIC X(80).
           05  ACCH-CREATED-BY            PIC X(12).
           05  ACCH-SURVEYOR-REF          PIC X(12).
           05  ACCH-TREATY-REF            PIC X(12).
           05  ACCH-APPROVED-FLAG         PIC X.
           05  ACCH-CARGO-CLASS           PIC X(4).
           05  ACCH-EXPIRY-DATE           PIC 9(8).
           05  ACCH-EXPIRY-DATE-R REDEFINES ACCH-EXPIRY-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-EFFECTIVE-DATE        PIC 9(8).
           05  ACCH-EFFECTIVE-DATE-R REDEFINES ACCH-EFFECTIVE-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCH-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCH-VESSEL-NAME           PIC X(40).
           05  ACCH-SETTLEMENT-DATE       PIC 9(8).
           05  ACCH-SETTLEMENT-DATE-R REDEFINES ACCH-SETTLEMENT-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-FILLER          PIC X(26).
