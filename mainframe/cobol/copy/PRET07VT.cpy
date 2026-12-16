      * ==================================================================
      * COPYBOOK : PRET07VT - GULF1TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET07VT.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(16).
           05  PRET-TREATY-REF            PIC X(12).
           05  PRET-CARGO-CLASS           PIC X(4).
           05  PRET-CREATED-BY            PIC X(12).
           05  PRET-QUANTITY              PIC S9(9) COMP.
           05  PRET-PERIL-CODE            PIC X(4).
           05  PRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRET-FILLER          PIC X(33).
