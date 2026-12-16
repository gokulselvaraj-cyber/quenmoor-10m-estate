      * ==================================================================
      * COPYBOOK : LEDR01GD - APAC REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR01GD.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(10).
           05  LEDR-LIEN-FLAG             PIC X.
           05  LEDR-CURRENCY-CODE         PIC X(3).
           05  LEDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDR-CANCELLED-FLAG        PIC X.
           05  LEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-TREATY-REF            PIC X(12).
           05  LEDR-SURVEYOR-REF          PIC X(12).
           05  LEDR-PRIORITY              PIC S9(9) COMP.
           05  LEDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDR-FILLER          PIC X(29).
