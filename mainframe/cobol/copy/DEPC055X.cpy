      * ==================================================================
      * COPYBOOK : DEPC055X - EMEA1CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC055X.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(12).
           05  DEPC-LINE-COUNT            PIC S9(9) COMP.
           05  DEPC-VOYAGE-REF            PIC X(16).
           05  DEPC-SETTLEMENT-DATE       PIC 9(8).
           05  DEPC-SETTLEMENT-DATE-R REDEFINES DEPC-SETTLEMENT-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPC-VESSEL-NAME           PIC X(40).
           05  DEPC-BROKER-REF            PIC X(14).
           05  DEPC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPC-FILLER          PIC X(37).
