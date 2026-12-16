      * ==================================================================
      * COPYBOOK : JOUR046Q - BALTIC REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR046Q.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(16).
           05  JOUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUR-CANCELLED-FLAG        PIC X.
           05  JOUR-CREATED-BY            PIC X(12).
           05  JOUR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUR-CARGO-CLASS           PIC X(4).
           05  JOUR-UPDATED-TS            PIC X(26).
           05  JOUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUR-SURVEYOR-REF          PIC X(12).
           05  JOUR-FILLER          PIC X(18).
