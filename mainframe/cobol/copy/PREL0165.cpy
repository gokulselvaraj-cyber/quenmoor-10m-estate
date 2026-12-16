      * ==================================================================
      * COPYBOOK : PREL0165 - APAC LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL0165.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(10).
           05  PREL-APPROVED-FLAG         PIC X.
           05  PREL-CARGO-CLASS           PIC X(4).
           05  PREL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREL-CONTACT-EMAIL         PIC X(80).
           05  PREL-BROKER-REF            PIC X(14).
           05  PREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREL-FILLER          PIC X(21).
