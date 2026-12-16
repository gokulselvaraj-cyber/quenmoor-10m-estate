      * ==================================================================
      * COPYBOOK : STAF03F9 - GULF FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF03F9.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(10).
           05  STAF-PORT-OF-LOADING       PIC X(5).
           05  STAF-EFFECTIVE-DATE        PIC 9(8).
           05  STAF-EFFECTIVE-DATE-R REDEFINES STAF-EFFECTIVE-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-SETTLEMENT-DATE       PIC 9(8).
           05  STAF-SETTLEMENT-DATE-R REDEFINES STAF-SETTLEMENT-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-LINE-COUNT            PIC S9(9) COMP.
           05  STAF-CREATED-TS            PIC X(26).
           05  STAF-CANCELLED-FLAG        PIC X.
           05  STAF-PRIORITY              PIC S9(9) COMP.
           05  STAF-FILLER          PIC X(37).
