      * ==================================================================
      * COPYBOOK : INVB07I3 - IBERIA1BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB07I3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(12).
           05  INVB-PERIL-CODE            PIC X(4).
           05  INVB-SURVEYOR-REF          PIC X(12).
           05  INVB-SETTLEMENT-DATE       PIC 9(8).
           05  INVB-SETTLEMENT-DATE-R REDEFINES INVB-SETTLEMENT-DATE.
               10  INVB-YYYY  PIC 9(4).
               10  INVB-MM    PIC 99.
               10  INVB-DD    PIC 99.
           05  INVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVB-EFFECTIVE-DATE        PIC 9(8).
           05  INVB-EFFECTIVE-DATE-R REDEFINES INVB-EFFECTIVE-DATE.
               10  INVB-YYYY  PIC 9(4).
               10  INVB-MM    PIC 99.
               10  INVB-DD    PIC 99.
           05  INVB-QUANTITY              PIC S9(9) COMP.
           05  INVB-CARGO-CLASS           PIC X(4).
           05  INVB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVB-CREATED-TS            PIC X(26).
           05  INVB-TREATY-REF            PIC X(12).
           05  INVB-FILLER          PIC X(19).
