      * ==================================================================
      * COPYBOOK : INVB00U3 - EMEA BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB00U3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(10).
           05  INVB-CARGO-CLASS           PIC X(4).
           05  INVB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-CREATED-BY            PIC X(12).
           05  INVB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVB-VESSEL-NAME           PIC X(40).
           05  INVB-EXPIRY-DATE           PIC 9(8).
           05  INVB-EXPIRY-DATE-R REDEFINES INVB-EXPIRY-DATE.
               10  INVB-YYYY  PIC 9(4).
               10  INVB-MM    PIC 99.
               10  INVB-DD    PIC 99.
           05  INVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVB-STATUS-CODE           PIC X(3).
           05  INVB-PRIORITY              PIC S9(9) COMP.
           05  INVB-PORT-OF-DISCHARGE     PIC X(5).
           05  INVB-FILLER          PIC X(19).
