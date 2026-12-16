      * ==================================================================
      * COPYBOOK : INVR03KF - GULF REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR03KF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(10).
           05  INVR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-SURVEYOR-REF          PIC X(12).
           05  INVR-TREATY-REF            PIC X(12).
           05  INVR-CREATED-BY            PIC X(12).
           05  INVR-CARGO-CLASS           PIC X(4).
           05  INVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVR-STATUS-CODE           PIC X(3).
           05  INVR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVR-PERIL-CODE            PIC X(4).
           05  INVR-FILLER          PIC X(31).
