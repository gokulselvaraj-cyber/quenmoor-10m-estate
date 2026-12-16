      * ==================================================================
      * COPYBOOK : PAYF00U4 - EMEA FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF00U4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(10).
           05  PAYF-LIEN-FLAG             PIC X.
           05  PAYF-LINE-COUNT            PIC S9(9) COMP.
           05  PAYF-CARGO-CLASS           PIC X(4).
           05  PAYF-PRIORITY              PIC S9(9) COMP.
           05  PAYF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYF-CREATED-TS            PIC X(26).
           05  PAYF-FILLER          PIC X(20).
