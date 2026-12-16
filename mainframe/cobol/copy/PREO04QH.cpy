      * ==================================================================
      * COPYBOOK : PREO04QH - LEVANT OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO04QH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(10).
           05  PREO-STATUS-CODE           PIC X(3).
           05  PREO-PERIL-CODE            PIC X(4).
           05  PREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREO-CARGO-CLASS           PIC X(4).
           05  PREO-CREATED-BY            PIC X(12).
           05  PREO-LINE-COUNT            PIC S9(9) COMP.
           05  PREO-BROKER-REF            PIC X(14).
           05  PREO-SETTLEMENT-DATE       PIC 9(8).
           05  PREO-SETTLEMENT-DATE-R REDEFINES PREO-SETTLEMENT-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREO-FILLER          PIC X(33).
