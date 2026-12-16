      * ==================================================================
      * COPYBOOK : PREL04I5 - LEVANT LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL04I5.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(16).
           05  PREL-VOYAGE-REF            PIC X(16).
           05  PREL-CREATED-BY            PIC X(12).
           05  PREL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREL-TREATY-REF            PIC X(12).
           05  PREL-VESSEL-NAME           PIC X(40).
           05  PREL-CURRENCY-CODE         PIC X(3).
           05  PREL-CARGO-CLASS           PIC X(4).
           05  PREL-FILLER          PIC X(21).
