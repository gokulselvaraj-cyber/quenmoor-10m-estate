      * ==================================================================
      * COPYBOOK : INVL01T3 - AMER LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL01T3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(10).
           05  INVL-CONTACT-EMAIL         PIC X(80).
           05  INVL-LINE-COUNT            PIC S9(9) COMP.
           05  INVL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVL-CARGO-CLASS           PIC X(4).
           05  INVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVL-SURVEYOR-REF          PIC X(12).
           05  INVL-CREATED-TS            PIC X(26).
           05  INVL-CREATED-BY            PIC X(12).
           05  INVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVL-FILLER          PIC X(31).
