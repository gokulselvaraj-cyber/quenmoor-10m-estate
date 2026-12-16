      * ==================================================================
      * COPYBOOK : CANB04M6 - LEVANT BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB04M6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(10).
           05  CANB-LINE-COUNT            PIC S9(9) COMP.
           05  CANB-VESSEL-NAME           PIC X(40).
           05  CANB-SETTLEMENT-DATE       PIC 9(8).
           05  CANB-SETTLEMENT-DATE-R REDEFINES CANB-SETTLEMENT-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-EFFECTIVE-DATE        PIC 9(8).
           05  CANB-EFFECTIVE-DATE-R REDEFINES CANB-EFFECTIVE-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-EXPIRY-DATE           PIC 9(8).
           05  CANB-EXPIRY-DATE-R REDEFINES CANB-EXPIRY-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANB-TREATY-REF            PIC X(12).
           05  CANB-SURVEYOR-REF          PIC X(12).
           05  CANB-CREATED-TS            PIC X(26).
           05  CANB-APPROVED-FLAG         PIC X.
           05  CANB-FILLER          PIC X(22).
