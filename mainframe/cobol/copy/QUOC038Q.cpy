      * ==================================================================
      * COPYBOOK : QUOC038Q - IBERIA CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC038Q.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(16).
           05  QUOC-INSURED-NAME          PIC X(60).
           05  QUOC-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOC-SURVEYOR-REF          PIC X(12).
           05  QUOC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOC-PORT-OF-LOADING       PIC X(5).
           05  QUOC-VESSEL-NAME           PIC X(40).
           05  QUOC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOC-STATUS-CODE           PIC X(3).
           05  QUOC-FILLER          PIC X(18).
