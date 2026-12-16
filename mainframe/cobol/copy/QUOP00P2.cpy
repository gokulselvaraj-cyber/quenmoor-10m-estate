      * ==================================================================
      * COPYBOOK : QUOP00P2 - EMEA PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP00P2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(16).
           05  QUOP-CREATED-BY            PIC X(12).
           05  QUOP-PRIORITY              PIC S9(9) COMP.
           05  QUOP-CURRENCY-CODE         PIC X(3).
           05  QUOP-CARGO-CLASS           PIC X(4).
           05  QUOP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOP-SURVEYOR-REF          PIC X(12).
           05  QUOP-SETTLEMENT-DATE       PIC 9(8).
           05  QUOP-SETTLEMENT-DATE-R REDEFINES QUOP-SETTLEMENT-DATE.
               10  QUOP-YYYY  PIC 9(4).
               10  QUOP-MM    PIC 99.
               10  QUOP-DD    PIC 99.
           05  QUOP-FILLER          PIC X(30).
