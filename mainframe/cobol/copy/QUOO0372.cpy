      * ==================================================================
      * COPYBOOK : QUOO0372 - IBERIA OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO0372.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(10).
           05  QUOO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOO-INSURED-NAME          PIC X(60).
           05  QUOO-PRIORITY              PIC S9(9) COMP.
           05  QUOO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOO-BROKER-REF            PIC X(14).
           05  QUOO-SURVEYOR-REF          PIC X(12).
           05  QUOO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOO-LIEN-FLAG             PIC X.
           05  QUOO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOO-CARGO-CLASS           PIC X(4).
           05  QUOO-TREATY-REF            PIC X(12).
           05  QUOO-FILLER          PIC X(30).
