      * ==================================================================
      * COPYBOOK : QUOS06RE - NORDIC1STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS06RE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(12).
           05  QUOS-BROKER-REF            PIC X(14).
           05  QUOS-CURRENCY-CODE         PIC X(3).
           05  QUOS-CONTACT-EMAIL         PIC X(80).
           05  QUOS-CARGO-CLASS           PIC X(4).
           05  QUOS-QUANTITY              PIC S9(9) COMP.
           05  QUOS-VOYAGE-REF            PIC X(16).
           05  QUOS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOS-FILLER          PIC X(18).
