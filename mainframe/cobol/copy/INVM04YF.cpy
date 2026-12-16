      * ==================================================================
      * COPYBOOK : INVM04YF - LEVANT MARINE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVM04YF.
           05  INVM-REC-TYPE        PIC X(2).
           05  INVM-INVOICE-NO            PIC X(12).
           05  INVM-MARINE-REF            PIC X(10).
           05  INVM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVM-CANCELLED-FLAG        PIC X.
           05  INVM-SURVEYOR-REF          PIC X(12).
           05  INVM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVM-CONTACT-EMAIL         PIC X(80).
           05  INVM-LIEN-FLAG             PIC X.
           05  INVM-UPDATED-TS            PIC X(26).
           05  INVM-PORT-OF-DISCHARGE     PIC X(5).
           05  INVM-FILLER          PIC X(31).
