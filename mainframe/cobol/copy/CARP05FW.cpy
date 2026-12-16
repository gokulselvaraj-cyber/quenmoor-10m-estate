      * ==================================================================
      * COPYBOOK : CARP05FW - EMEA1PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP05FW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(10).
           05  CARP-UPDATED-TS            PIC X(26).
           05  CARP-LINE-COUNT            PIC S9(9) COMP.
           05  CARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARP-CARGO-CLASS           PIC X(4).
           05  CARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARP-VOYAGE-REF            PIC X(16).
           05  CARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARP-PERIL-CODE            PIC X(4).
           05  CARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARP-PORT-OF-LOADING       PIC X(5).
           05  CARP-SURVEYOR-REF          PIC X(12).
           05  CARP-FILLER          PIC X(36).
