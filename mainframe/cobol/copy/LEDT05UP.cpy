      * ==================================================================
      * COPYBOOK : LEDT05UP - APAC1TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT05UP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(12).
           05  LEDT-CARGO-CLASS           PIC X(4).
           05  LEDT-SETTLEMENT-DATE       PIC 9(8).
           05  LEDT-SETTLEMENT-DATE-R REDEFINES LEDT-SETTLEMENT-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-UPDATED-TS            PIC X(26).
           05  LEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDT-VESSEL-NAME           PIC X(40).
           05  LEDT-VOYAGE-REF            PIC X(16).
           05  LEDT-CREATED-TS            PIC X(26).
           05  LEDT-FILLER          PIC X(17).
