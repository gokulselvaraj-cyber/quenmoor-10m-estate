      * ==================================================================
      * COPYBOOK : RATO034G - IBERIA OFFSHORE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATO034G.
           05  RATO-REC-TYPE        PIC X(2).
           05  RATO-RATE-NO               PIC X(12).
           05  RATO-OFFSHORE-REF          PIC X(10).
           05  RATO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATO-APPROVED-FLAG         PIC X.
           05  RATO-BROKER-REF            PIC X(14).
           05  RATO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATO-PORT-OF-LOADING       PIC X(5).
           05  RATO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATO-CONTACT-EMAIL         PIC X(80).
           05  RATO-FILLER          PIC X(32).
