      * ==================================================================
      * COPYBOOK : RECH03GZ - GULF HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH03GZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-CREATED-BY            PIC X(12).
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECH-SETTLEMENT-DATE       PIC 9(8).
           05  RECH-SETTLEMENT-DATE-R REDEFINES RECH-SETTLEMENT-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-FILLER          PIC X(27).
