      * ==================================================================
      * COPYBOOK : JOUR032Q - IBERIA REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR032Q.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(12).
           05  JOUR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUR-CARGO-CLASS           PIC X(4).
           05  JOUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUR-CONTACT-EMAIL         PIC X(80).
           05  JOUR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUR-SETTLEMENT-DATE       PIC 9(8).
           05  JOUR-SETTLEMENT-DATE-R REDEFINES JOUR-SETTLEMENT-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-FILLER          PIC X(18).
