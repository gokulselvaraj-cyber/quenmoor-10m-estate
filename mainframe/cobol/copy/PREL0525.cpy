      * ==================================================================
      * COPYBOOK : PREL0525 - EMEA1LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL0525.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(10).
           05  PREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREL-CURRENCY-CODE         PIC X(3).
           05  PREL-CARGO-CLASS           PIC X(4).
           05  PREL-TREATY-REF            PIC X(12).
           05  PREL-CONTACT-EMAIL         PIC X(80).
           05  PREL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREL-FILLER          PIC X(21).
