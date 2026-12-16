      * ==================================================================
      * COPYBOOK : INVB03M3 - GULF BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB03M3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(12).
           05  INVB-CONTACT-EMAIL         PIC X(80).
           05  INVB-COUNTRY-CODE          PIC X(2).
           05  INVB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVB-QUANTITY              PIC S9(9) COMP.
           05  INVB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVB-APPROVED-FLAG         PIC X.
           05  INVB-CREATED-TS            PIC X(26).
           05  INVB-REMARKS               PIC X(120).
           05  INVB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-PORT-OF-LOADING       PIC X(5).
           05  INVB-FILLER          PIC X(19).
