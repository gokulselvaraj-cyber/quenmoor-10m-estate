      * ==================================================================
      * COPYBOOK : INVM00IF - MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM00IF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(10).
           05  INVM-CREATED-BY            PIC X(12).
           05  INVM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVM-CONTACT-EMAIL         PIC X(80).
           05  INVM-PERIL-CODE            PIC X(4).
           05  INVM-SURVEYOR-REF          PIC X(12).
           05  INVM-PORT-OF-DISCHARGE     PIC X(5).
           05  INVM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVM-UPDATED-TS            PIC X(26).
           05  INVM-FILLER          PIC X(31).
