      * ==================================================================
      * COPYBOOK : CANL07T6 - GULF1LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL07T6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(12).
           05  CANL-BROKER-REF            PIC X(14).
           05  CANL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANL-SURVEYOR-REF          PIC X(12).
           05  CANL-EXPIRY-DATE           PIC 9(8).
           05  CANL-EXPIRY-DATE-R REDEFINES CANL-EXPIRY-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-TREATY-REF            PIC X(12).
           05  CANL-LINE-COUNT            PIC S9(9) COMP.
           05  CANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANL-CONTACT-EMAIL         PIC X(80).
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-SETTLEMENT-DATE       PIC 9(8).
           05  CANL-SETTLEMENT-DATE-R REDEFINES CANL-SETTLEMENT-DATE.
               10  CANL-YYYY  PIC 9(4).
               10  CANL-MM    PIC 99.
               10  CANL-DD    PIC 99.
           05  CANL-CURRENCY-CODE         PIC X(3).
           05  CANL-FILLER          PIC X(34).
