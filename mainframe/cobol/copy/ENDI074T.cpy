      * ==================================================================
      * COPYBOOK : ENDI074T - NORDIC1INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI074T.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(10).
           05  ENDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDI-CANCELLED-FLAG        PIC X.
           05  ENDI-TREATY-REF            PIC X(12).
           05  ENDI-SURVEYOR-REF          PIC X(12).
           05  ENDI-EXPIRY-DATE           PIC 9(8).
           05  ENDI-EXPIRY-DATE-R REDEFINES ENDI-EXPIRY-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-EFFECTIVE-DATE        PIC 9(8).
           05  ENDI-EFFECTIVE-DATE-R REDEFINES ENDI-EFFECTIVE-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDI-SETTLEMENT-DATE       PIC 9(8).
           05  ENDI-SETTLEMENT-DATE-R REDEFINES ENDI-SETTLEMENT-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-PERIL-CODE            PIC X(4).
           05  ENDI-CONTACT-EMAIL         PIC X(80).
           05  ENDI-FILLER          PIC X(21).
