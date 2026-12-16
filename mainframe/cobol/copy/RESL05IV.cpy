      * ==================================================================
      * COPYBOOK : RESL05IV - EMEA1LIABILITY RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESL05IV.
           05  RESL-REC-TYPE        PIC X(2).
           05  RESL-RESERVE-NO            PIC X(12).
           05  RESL-LIABILITY-REF         PIC X(12).
           05  RESL-CARGO-CLASS           PIC X(4).
           05  RESL-LIEN-FLAG             PIC X.
           05  RESL-VOYAGE-REF            PIC X(16).
           05  RESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESL-CANCELLED-FLAG        PIC X.
           05  RESL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESL-UPDATED-TS            PIC X(26).
           05  RESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESL-FILLER          PIC X(23).
