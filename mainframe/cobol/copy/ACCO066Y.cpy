      * ==================================================================
      * COPYBOOK : ACCO066Y - AMER1OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO066Y.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(12).
           05  ACCO-LIEN-FLAG             PIC X.
           05  ACCO-INSURED-NAME          PIC X(60).
           05  ACCO-CONTACT-EMAIL         PIC X(80).
           05  ACCO-APPROVED-FLAG         PIC X.
           05  ACCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCO-CARGO-CLASS           PIC X(4).
           05  ACCO-CANCELLED-FLAG        PIC X.
           05  ACCO-FILLER          PIC X(26).
