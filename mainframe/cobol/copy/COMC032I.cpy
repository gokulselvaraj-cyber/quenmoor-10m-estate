      * ==================================================================
      * COPYBOOK : COMC032I - IBERIA CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC032I.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(16).
           05  COMC-SETTLEMENT-DATE       PIC 9(8).
           05  COMC-SETTLEMENT-DATE-R REDEFINES COMC-SETTLEMENT-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-PORT-OF-DISCHARGE     PIC X(5).
           05  COMC-UPDATED-TS            PIC X(26).
           05  COMC-COUNTRY-CODE          PIC X(2).
           05  COMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMC-CANCELLED-FLAG        PIC X.
           05  COMC-EXPIRY-DATE           PIC 9(8).
           05  COMC-EXPIRY-DATE-R REDEFINES COMC-EXPIRY-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-INSURED-NAME          PIC X(60).
           05  COMC-TREATY-REF            PIC X(12).
           05  COMC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-FILLER          PIC X(34).
