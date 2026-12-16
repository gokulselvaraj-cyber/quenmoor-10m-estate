      * ==================================================================
      * COPYBOOK : CONS03MY - GULF STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS03MY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-CARGO-CLASS           PIC X(4).
           05  CONS-FILLER          PIC X(26).
