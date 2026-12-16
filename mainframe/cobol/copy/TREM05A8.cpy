      * ==================================================================
      * COPYBOOK : TREM05A8 - EMEA1MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM05A8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(10).
           05  TREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREM-APPROVED-FLAG         PIC X.
           05  TREM-PERIL-CODE            PIC X(4).
           05  TREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREM-SURVEYOR-REF          PIC X(12).
           05  TREM-BROKER-REF            PIC X(14).
           05  TREM-VESSEL-NAME           PIC X(40).
           05  TREM-SETTLEMENT-DATE       PIC 9(8).
           05  TREM-SETTLEMENT-DATE-R REDEFINES TREM-SETTLEMENT-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-CARGO-CLASS           PIC X(4).
           05  TREM-VOYAGE-REF            PIC X(16).
           05  TREM-EFFECTIVE-DATE        PIC 9(8).
           05  TREM-EFFECTIVE-DATE-R REDEFINES TREM-EFFECTIVE-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-FILLER          PIC X(24).
