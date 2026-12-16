      * ==================================================================
      * COPYBOOK : INVL07D3 - IBERIA1LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL07D3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(16).
           05  INVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVL-PRIORITY              PIC S9(9) COMP.
           05  INVL-CARGO-CLASS           PIC X(4).
           05  INVL-CURRENCY-CODE         PIC X(3).
           05  INVL-CONTACT-EMAIL         PIC X(80).
           05  INVL-QUANTITY              PIC S9(9) COMP.
           05  INVL-LINE-COUNT            PIC S9(9) COMP.
           05  INVL-REMARKS               PIC X(120).
           05  INVL-CREATED-TS            PIC X(26).
           05  INVL-STATUS-CODE           PIC X(3).
           05  INVL-FILLER          PIC X(31).
