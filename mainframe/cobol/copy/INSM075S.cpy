      * ==================================================================
      * COPYBOOK : INSM075S - NORDIC1MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM075S.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-STATUS-CODE           PIC X(3).
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-SETTLEMENT-DATE       PIC 9(8).
           05  INSM-SETTLEMENT-DATE-R REDEFINES INSM-SETTLEMENT-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-FILLER          PIC X(32).
