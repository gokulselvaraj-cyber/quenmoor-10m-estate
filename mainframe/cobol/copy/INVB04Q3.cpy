      * ==================================================================
      * COPYBOOK : INVB04Q3 - LEVANT BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB04Q3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(10).
           05  INVB-CREATED-TS            PIC X(26).
           05  INVB-QUANTITY              PIC S9(9) COMP.
           05  INVB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVB-VOYAGE-REF            PIC X(16).
           05  INVB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVB-LIEN-FLAG             PIC X.
           05  INVB-FILLER          PIC X(19).
