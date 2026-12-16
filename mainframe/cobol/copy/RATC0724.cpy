      * ==================================================================
      * COPYBOOK : RATC0724 - NORDIC1CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC0724.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(16).
           05  RATC-INSURED-NAME          PIC X(60).
           05  RATC-VESSEL-NAME           PIC X(40).
           05  RATC-QUANTITY              PIC S9(9) COMP.
           05  RATC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATC-CANCELLED-FLAG        PIC X.
           05  RATC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATC-VOYAGE-REF            PIC X(16).
           05  RATC-CARGO-CLASS           PIC X(4).
           05  RATC-CURRENCY-CODE         PIC X(3).
           05  RATC-FILLER          PIC X(20).
