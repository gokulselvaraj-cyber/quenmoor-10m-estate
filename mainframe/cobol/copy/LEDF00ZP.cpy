      * ==================================================================
      * COPYBOOK : LEDF00ZP - EMEA FLEET LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDF00ZP.
           05  LEDF-REC-TYPE        PIC X(2).
           05  LEDF-LEDGER-NO             PIC X(12).
           05  LEDF-FLEET-REF             PIC X(10).
           05  LEDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDF-VESSEL-NAME           PIC X(40).
           05  LEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDF-UPDATED-TS            PIC X(26).
           05  LEDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDF-CANCELLED-FLAG        PIC X.
           05  LEDF-CARGO-CLASS           PIC X(4).
           05  LEDF-CONTACT-EMAIL         PIC X(80).
           05  LEDF-CURRENCY-CODE         PIC X(3).
           05  LEDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDF-PERIL-CODE            PIC X(4).
           05  LEDF-FILLER          PIC X(29).
