      * ==================================================================
      * COPYBOOK : INSC07NF - IBERIA1CARGO INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC07NF.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSURED-NO            PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-VOYAGE-REF            PIC X(16).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-CREATED-TS            PIC X(26).
           05  INSC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-SETTLEMENT-DATE       PIC 9(8).
           05  INSC-SETTLEMENT-DATE-R REDEFINES INSC-SETTLEMENT-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-FILLER          PIC X(19).
