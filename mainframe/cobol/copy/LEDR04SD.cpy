      * ==================================================================
      * COPYBOOK : LEDR04SD - LEVANT REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR04SD.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(10).
           05  LEDR-APPROVED-FLAG         PIC X.
           05  LEDR-CARGO-CLASS           PIC X(4).
           05  LEDR-PERIL-CODE            PIC X(4).
           05  LEDR-STATUS-CODE           PIC X(3).
           05  LEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-CURRENCY-CODE         PIC X(3).
           05  LEDR-LINE-COUNT            PIC S9(9) COMP.
           05  LEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDR-VESSEL-NAME           PIC X(40).
           05  LEDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDR-PRIORITY              PIC S9(9) COMP.
           05  LEDR-FILLER          PIC X(29).
