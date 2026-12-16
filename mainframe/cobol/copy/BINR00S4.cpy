      * ==================================================================
      * COPYBOOK : BINR00S4 - EMEA REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR00S4.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(16).
           05  BINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINR-SURVEYOR-REF          PIC X(12).
           05  BINR-BROKER-REF            PIC X(14).
           05  BINR-QUANTITY              PIC S9(9) COMP.
           05  BINR-CARGO-CLASS           PIC X(4).
           05  BINR-PERIL-CODE            PIC X(4).
           05  BINR-APPROVED-FLAG         PIC X.
           05  BINR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINR-VOYAGE-REF            PIC X(16).
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-PRIORITY              PIC S9(9) COMP.
           05  BINR-FILLER          PIC X(20).
