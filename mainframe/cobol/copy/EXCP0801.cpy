      * ==================================================================
      * COPYBOOK : EXCP0801 - GULF1PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP0801.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(10).
           05  EXCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCP-EXPIRY-DATE           PIC 9(8).
           05  EXCP-EXPIRY-DATE-R REDEFINES EXCP-EXPIRY-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-CREATED-BY            PIC X(12).
           05  EXCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCP-CURRENCY-CODE         PIC X(3).
           05  EXCP-CARGO-CLASS           PIC X(4).
           05  EXCP-FILLER          PIC X(17).
