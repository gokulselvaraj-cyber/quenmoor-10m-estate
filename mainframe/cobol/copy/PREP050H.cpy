      * ==================================================================
      * COPYBOOK : PREP050H - EMEA1PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP050H.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREP-BROKER-REF            PIC X(14).
           05  PREP-EXPIRY-DATE           PIC 9(8).
           05  PREP-EXPIRY-DATE-R REDEFINES PREP-EXPIRY-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-VESSEL-NAME           PIC X(40).
           05  PREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-CARGO-CLASS           PIC X(4).
           05  PREP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREP-FILLER          PIC X(33).
