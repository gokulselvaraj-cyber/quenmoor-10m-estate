      * ==================================================================
      * COPYBOOK : CESF042J - BALTIC FLEET CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESF042J.
           05  CESF-REC-TYPE        PIC X(2).
           05  CESF-CESSION-NO            PIC X(12).
           05  CESF-FLEET-REF             PIC X(12).
           05  CESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESF-CANCELLED-FLAG        PIC X.
           05  CESF-INSURED-NAME          PIC X(60).
           05  CESF-CARGO-CLASS           PIC X(4).
           05  CESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESF-VOYAGE-REF            PIC X(16).
           05  CESF-LINE-COUNT            PIC S9(9) COMP.
           05  CESF-PORT-OF-LOADING       PIC X(5).
           05  CESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESF-PERIL-CODE            PIC X(4).
           05  CESF-FILLER          PIC X(35).
