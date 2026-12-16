      * ==================================================================
      * COPYBOOK : INVL02X3 - IBERIA LIABILITY INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVL02X3.
           05  INVL-REC-TYPE        PIC X(2).
           05  INVL-INVOICE-NO            PIC X(12).
           05  INVL-LIABILITY-REF         PIC X(16).
           05  INVL-TREATY-REF            PIC X(12).
           05  INVL-VOYAGE-REF            PIC X(16).
           05  INVL-PORT-OF-LOADING       PIC X(5).
           05  INVL-PERIL-CODE            PIC X(4).
           05  INVL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVL-CARGO-CLASS           PIC X(4).
           05  INVL-CONTACT-EMAIL         PIC X(80).
           05  INVL-CURRENCY-CODE         PIC X(3).
           05  INVL-STATUS-CODE           PIC X(3).
           05  INVL-FILLER          PIC X(31).
