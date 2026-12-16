      * ==================================================================
      * COPYBOOK : INSC00EG - CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC00EG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-CANCELLED-FLAG        PIC X.
           05  INSC-SETTLEMENT-DATE       PIC 9(8).
           05  INSC-SETTLEMENT-DATE-R REDEFINES INSC-SETTLEMENT-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-EXPIRY-DATE           PIC 9(8).
           05  INSC-EXPIRY-DATE-R REDEFINES INSC-EXPIRY-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-CREATED-BY            PIC X(12).
           05  INSC-QUANTITY              PIC S9(9) COMP.
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-FILLER          PIC X(32).
