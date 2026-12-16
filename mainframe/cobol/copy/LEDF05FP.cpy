      * ==================================================================
      * COPYBOOK : LEDF05FP - EMEA1FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF05FP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(10).
           05  LEDF-CARGO-CLASS           PIC X(4).
           05  LEDF-COUNTRY-CODE          PIC X(2).
           05  LEDF-LINE-COUNT            PIC S9(9) COMP.
           05  LEDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDF-CONTACT-EMAIL         PIC X(80).
           05  LEDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDF-VESSEL-NAME           PIC X(40).
           05  LEDF-FILLER          PIC X(29).
