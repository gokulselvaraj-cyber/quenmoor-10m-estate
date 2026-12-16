      * ==================================================================
      * COPYBOOK : INVF033R - IBERIA FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF033R.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(16).
           05  INVF-PORT-OF-LOADING       PIC X(5).
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-REMARKS               PIC X(120).
           05  INVF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVF-CARGO-CLASS           PIC X(4).
           05  INVF-PORT-OF-DISCHARGE     PIC X(5).
           05  INVF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVF-TREATY-REF            PIC X(12).
           05  INVF-LIEN-FLAG             PIC X.
           05  INVF-LINE-COUNT            PIC S9(9) COMP.
           05  INVF-FILLER          PIC X(31).
