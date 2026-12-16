      * ==================================================================
      * COPYBOOK : LEDR05WD - APAC1REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR05WD.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(16).
           05  LEDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-CANCELLED-FLAG        PIC X.
           05  LEDR-EXPIRY-DATE           PIC 9(8).
           05  LEDR-EXPIRY-DATE-R REDEFINES LEDR-EXPIRY-DATE.
               10  LEDR-YYYY  PIC 9(4).
               10  LEDR-MM    PIC 99.
               10  LEDR-DD    PIC 99.
           05  LEDR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-FILLER          PIC X(29).
