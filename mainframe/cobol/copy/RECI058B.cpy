      * ==================================================================
      * COPYBOOK : RECI058B - EMEA1INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI058B.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(12).
           05  RECI-SURVEYOR-REF          PIC X(12).
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-UPDATED-TS            PIC X(26).
           05  RECI-VOYAGE-REF            PIC X(16).
           05  RECI-PERIL-CODE            PIC X(4).
           05  RECI-LIEN-FLAG             PIC X.
           05  RECI-CARGO-CLASS           PIC X(4).
           05  RECI-CREATED-TS            PIC X(26).
           05  RECI-SETTLEMENT-DATE       PIC 9(8).
           05  RECI-SETTLEMENT-DATE-R REDEFINES RECI-SETTLEMENT-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-FILLER          PIC X(27).
