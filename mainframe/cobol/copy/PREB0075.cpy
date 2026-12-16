      * ==================================================================
      * COPYBOOK : PREB0075 - BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB0075.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(10).
           05  PREB-PERIL-CODE            PIC X(4).
           05  PREB-CREATED-BY            PIC X(12).
           05  PREB-PRIORITY              PIC S9(9) COMP.
           05  PREB-INSURED-NAME          PIC X(60).
           05  PREB-CARGO-CLASS           PIC X(4).
           05  PREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREB-LIEN-FLAG             PIC X.
           05  PREB-APPROVED-FLAG         PIC X.
           05  PREB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREB-SETTLEMENT-DATE       PIC 9(8).
           05  PREB-SETTLEMENT-DATE-R REDEFINES PREB-SETTLEMENT-DATE.
               10  PREB-YYYY  PIC 9(4).
               10  PREB-MM    PIC 99.
               10  PREB-DD    PIC 99.
           05  PREB-CREATED-TS            PIC X(26).
           05  PREB-FILLER          PIC X(33).
