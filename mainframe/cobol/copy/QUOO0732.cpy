      * ==================================================================
      * COPYBOOK : QUOO0732 - NORDIC1OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO0732.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(10).
           05  QUOO-LIEN-FLAG             PIC X.
           05  QUOO-QUANTITY              PIC S9(9) COMP.
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOO-CONTACT-EMAIL         PIC X(80).
           05  QUOO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOO-UPDATED-TS            PIC X(26).
           05  QUOO-FILLER          PIC X(30).
