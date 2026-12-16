      * ==================================================================
      * COPYBOOK : SLIM074H - NORDIC1MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM074H.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(10).
           05  SLIM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIM-SURVEYOR-REF          PIC X(12).
           05  SLIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIM-CARGO-CLASS           PIC X(4).
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIM-PERIL-CODE            PIC X(4).
           05  SLIM-FILLER          PIC X(33).
