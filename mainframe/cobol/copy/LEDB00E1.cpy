      * ==================================================================
      * COPYBOOK : LEDB00E1 - BROKER LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDB00E1.
           05  LEDB-REC-TYPE        PIC X(2).
           05  LEDB-LEDGER-NO             PIC X(12).
           05  LEDB-BROKER-REF            PIC X(10).
           05  LEDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDB-QUANTITY              PIC S9(9) COMP.
           05  LEDB-EXPIRY-DATE           PIC 9(8).
           05  LEDB-EXPIRY-DATE-R REDEFINES LEDB-EXPIRY-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-VESSEL-NAME           PIC X(40).
           05  LEDB-LIEN-FLAG             PIC X.
           05  LEDB-PRIORITY              PIC S9(9) COMP.
           05  LEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDB-TREATY-REF            PIC X(12).
           05  LEDB-APPROVED-FLAG         PIC X.
           05  LEDB-CREATED-TS            PIC X(26).
           05  LEDB-SETTLEMENT-DATE       PIC 9(8).
           05  LEDB-SETTLEMENT-DATE-R REDEFINES LEDB-SETTLEMENT-DATE.
               10  LEDB-YYYY  PIC 9(4).
               10  LEDB-MM    PIC 99.
               10  LEDB-DD    PIC 99.
           05  LEDB-CARGO-CLASS           PIC X(4).
           05  LEDB-FILLER          PIC X(17).
