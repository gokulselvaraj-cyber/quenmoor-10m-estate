      * ==================================================================
      * COPYBOOK : RECI01CB - APAC INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI01CB.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-CREATED-TS            PIC X(26).
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-CURRENCY-CODE         PIC X(3).
           05  RECI-LIEN-FLAG             PIC X.
           05  RECI-APPROVED-FLAG         PIC X.
           05  RECI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECI-CARGO-CLASS           PIC X(4).
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-QUANTITY              PIC S9(9) COMP.
           05  RECI-FILLER          PIC X(27).
