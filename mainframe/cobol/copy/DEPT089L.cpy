      * ==================================================================
      * COPYBOOK : DEPT089L - GULF1TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT089L.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(16).
           05  DEPT-CREATED-TS            PIC X(26).
           05  DEPT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPT-CARGO-CLASS           PIC X(4).
           05  DEPT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPT-LIEN-FLAG             PIC X.
           05  DEPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-FILLER          PIC X(25).
