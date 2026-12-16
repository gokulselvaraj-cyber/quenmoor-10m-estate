      * ==================================================================
      * COPYBOOK : PREB06B5 - AMER1BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB06B5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREB-CARGO-CLASS           PIC X(4).
           05  PREB-LIEN-FLAG             PIC X.
           05  PREB-CONTACT-EMAIL         PIC X(80).
           05  PREB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREB-STATUS-CODE           PIC X(3).
           05  PREB-FILLER          PIC X(33).
