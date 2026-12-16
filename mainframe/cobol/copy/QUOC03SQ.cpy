      * ==================================================================
      * COPYBOOK : QUOC03SQ - GULF CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC03SQ.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(10).
           05  QUOC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOC-PORT-OF-LOADING       PIC X(5).
           05  QUOC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOC-COUNTRY-CODE          PIC X(2).
           05  QUOC-APPROVED-FLAG         PIC X.
           05  QUOC-CARGO-CLASS           PIC X(4).
           05  QUOC-VOYAGE-REF            PIC X(16).
           05  QUOC-REMARKS               PIC X(120).
           05  QUOC-FILLER          PIC X(18).
