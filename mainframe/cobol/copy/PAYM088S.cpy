      * ==================================================================
      * COPYBOOK : PAYM088S - GULF1MARINE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYM088S.
           05  PAYM-REC-TYPE        PIC X(2).
           05  PAYM-PAYMENT-NO            PIC X(12).
           05  PAYM-MARINE-REF            PIC X(16).
           05  PAYM-CARGO-CLASS           PIC X(4).
           05  PAYM-SETTLEMENT-DATE       PIC 9(8).
           05  PAYM-SETTLEMENT-DATE-R REDEFINES PAYM-SETTLEMENT-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-COUNTRY-CODE          PIC X(2).
           05  PAYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYM-CURRENCY-CODE         PIC X(3).
           05  PAYM-VOYAGE-REF            PIC X(16).
           05  PAYM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYM-EFFECTIVE-DATE        PIC 9(8).
           05  PAYM-EFFECTIVE-DATE-R REDEFINES PAYM-EFFECTIVE-DATE.
               10  PAYM-YYYY  PIC 9(4).
               10  PAYM-MM    PIC 99.
               10  PAYM-DD    PIC 99.
           05  PAYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYM-FILLER          PIC X(20).
