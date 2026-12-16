      * ==================================================================
      * COPYBOOK : INVR00SF - EMEA REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR00SF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(12).
           05  INVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVR-VOYAGE-REF            PIC X(16).
           05  INVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVR-QUANTITY              PIC S9(9) COMP.
           05  INVR-REMARKS               PIC X(120).
           05  INVR-INSURED-NAME          PIC X(60).
           05  INVR-STATUS-CODE           PIC X(3).
           05  INVR-FILLER          PIC X(31).
