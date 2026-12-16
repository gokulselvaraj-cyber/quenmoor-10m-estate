      * ==================================================================
      * COPYBOOK : INVP02BF - NORDIC PROJECT INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVP02BF.
           05  INVP-REC-TYPE        PIC X(2).
           05  INVP-INVOICE-NO            PIC X(12).
           05  INVP-PROJECT-REF           PIC X(16).
           05  INVP-CURRENCY-CODE         PIC X(3).
           05  INVP-PORT-OF-LOADING       PIC X(5).
           05  INVP-CARGO-CLASS           PIC X(4).
           05  INVP-LINE-COUNT            PIC S9(9) COMP.
           05  INVP-CONTACT-EMAIL         PIC X(80).
           05  INVP-VOYAGE-REF            PIC X(16).
           05  INVP-REMARKS               PIC X(120).
           05  INVP-BROKER-REF            PIC X(14).
           05  INVP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVP-FILLER          PIC X(19).
