      * ==================================================================
      * COPYBOOK : COMC04QI - LEVANT CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC04QI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(16).
           05  COMC-APPROVED-FLAG         PIC X.
           05  COMC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMC-VESSEL-NAME           PIC X(40).
           05  COMC-CREATED-TS            PIC X(26).
           05  COMC-PERIL-CODE            PIC X(4).
           05  COMC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMC-CONTACT-EMAIL         PIC X(80).
           05  COMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMC-SETTLEMENT-DATE       PIC 9(8).
           05  COMC-SETTLEMENT-DATE-R REDEFINES COMC-SETTLEMENT-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-FILLER          PIC X(34).
