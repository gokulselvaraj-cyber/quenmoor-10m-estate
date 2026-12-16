      * ==================================================================
      * COPYBOOK : PREO032H - IBERIA OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO032H.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(16).
           05  PREO-TREATY-REF            PIC X(12).
           05  PREO-CREATED-TS            PIC X(26).
           05  PREO-SURVEYOR-REF          PIC X(12).
           05  PREO-APPROVED-FLAG         PIC X.
           05  PREO-CARGO-CLASS           PIC X(4).
           05  PREO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-CONTACT-EMAIL         PIC X(80).
           05  PREO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREO-FILLER          PIC X(33).
