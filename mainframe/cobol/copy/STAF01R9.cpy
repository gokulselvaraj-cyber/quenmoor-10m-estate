      * ==================================================================
      * COPYBOOK : STAF01R9 - AMER FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF01R9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAF-CARGO-CLASS           PIC X(4).
           05  STAF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAF-SETTLEMENT-DATE       PIC 9(8).
           05  STAF-SETTLEMENT-DATE-R REDEFINES STAF-SETTLEMENT-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-CREATED-TS            PIC X(26).
           05  STAF-VOYAGE-REF            PIC X(16).
           05  STAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAF-QUANTITY              PIC S9(9) COMP.
           05  STAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAF-CANCELLED-FLAG        PIC X.
           05  STAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAF-FILLER          PIC X(37).
