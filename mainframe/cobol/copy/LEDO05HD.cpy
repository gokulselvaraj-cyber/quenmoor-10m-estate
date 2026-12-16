      * ==================================================================
      * COPYBOOK : LEDO05HD - EMEA1OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO05HD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(10).
           05  LEDO-CARGO-CLASS           PIC X(4).
           05  LEDO-INSURED-NAME          PIC X(60).
           05  LEDO-SURVEYOR-REF          PIC X(12).
           05  LEDO-TREATY-REF            PIC X(12).
           05  LEDO-CREATED-TS            PIC X(26).
           05  LEDO-VESSEL-NAME           PIC X(40).
           05  LEDO-SETTLEMENT-DATE       PIC 9(8).
           05  LEDO-SETTLEMENT-DATE-R REDEFINES LEDO-SETTLEMENT-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-FILLER          PIC X(17).
