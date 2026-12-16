      * ==================================================================
      * COPYBOOK : INST04N3 - LEVANT TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST04N3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-PERIL-CODE            PIC X(4).
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-VESSEL-NAME           PIC X(40).
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-PORT-OF-DISCHARGE     PIC X(5).
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-REMARKS               PIC X(120).
           05  INST-APPROVED-FLAG         PIC X.
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(31).
