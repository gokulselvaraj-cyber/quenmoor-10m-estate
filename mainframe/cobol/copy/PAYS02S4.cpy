      * ==================================================================
      * COPYBOOK : PAYS02S4 - IBERIA STORAGE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYS02S4.
           05  PAYS-REC-TYPE        PIC X(2).
           05  PAYS-PAYMENT-NO            PIC X(12).
           05  PAYS-STORAGE-REF           PIC X(16).
           05  PAYS-SETTLEMENT-DATE       PIC 9(8).
           05  PAYS-SETTLEMENT-DATE-R REDEFINES PAYS-SETTLEMENT-DATE.
               10  PAYS-YYYY  PIC 9(4).
               10  PAYS-MM    PIC 99.
               10  PAYS-DD    PIC 99.
           05  PAYS-CARGO-CLASS           PIC X(4).
           05  PAYS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYS-COUNTRY-CODE          PIC X(2).
           05  PAYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYS-PERIL-CODE            PIC X(4).
           05  PAYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYS-FILLER          PIC X(20).
