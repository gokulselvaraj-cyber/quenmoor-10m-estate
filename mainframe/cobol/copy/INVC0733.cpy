      * ==================================================================
      * COPYBOOK : INVC0733 - NORDIC1CARGO INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVC0733.
           05  INVC-REC-TYPE        PIC X(2).
           05  INVC-INVOICE-NO            PIC X(12).
           05  INVC-CARGO-REF             PIC X(12).
           05  INVC-INSURED-NAME          PIC X(60).
           05  INVC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVC-PORT-OF-LOADING       PIC X(5).
           05  INVC-APPROVED-FLAG         PIC X.
           05  INVC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVC-COUNTRY-CODE          PIC X(2).
           05  INVC-LINE-COUNT            PIC S9(9) COMP.
           05  INVC-BROKER-REF            PIC X(14).
           05  INVC-PRIORITY              PIC S9(9) COMP.
           05  INVC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVC-FILLER          PIC X(31).
