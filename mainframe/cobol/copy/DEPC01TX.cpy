      * ==================================================================
      * COPYBOOK : DEPC01TX - AMER CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC01TX.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(16).
           05  DEPC-QUANTITY              PIC S9(9) COMP.
           05  DEPC-BROKER-REF            PIC X(14).
           05  DEPC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPC-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPC-COUNTRY-CODE          PIC X(2).
           05  DEPC-STATUS-CODE           PIC X(3).
           05  DEPC-INSURED-NAME          PIC X(60).
           05  DEPC-UPDATED-TS            PIC X(26).
           05  DEPC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPC-FILLER          PIC X(37).
