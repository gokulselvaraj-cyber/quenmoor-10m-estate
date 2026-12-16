      * ==================================================================
      * COPYBOOK : LEDR020D - AMER REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR020D.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(12).
           05  LEDR-CREATED-TS            PIC X(26).
           05  LEDR-TREATY-REF            PIC X(12).
           05  LEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDR-VOYAGE-REF            PIC X(16).
           05  LEDR-CONTACT-EMAIL         PIC X(80).
           05  LEDR-CARGO-CLASS           PIC X(4).
           05  LEDR-BROKER-REF            PIC X(14).
           05  LEDR-UPDATED-TS            PIC X(26).
           05  LEDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDR-QUANTITY              PIC S9(9) COMP.
           05  LEDR-LINE-COUNT            PIC S9(9) COMP.
           05  LEDR-FILLER          PIC X(29).
