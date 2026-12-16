      * ==================================================================
      * COPYBOOK : BINR0084 - REINSURANCE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINR0084.
           05  BINR-REC-TYPE        PIC X(2).
           05  BINR-BINDER-NO             PIC X(12).
           05  BINR-REINSURANCE-REF       PIC X(12).
           05  BINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINR-BROKER-REF            PIC X(14).
           05  BINR-QUANTITY              PIC S9(9) COMP.
           05  BINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINR-CONTACT-EMAIL         PIC X(80).
           05  BINR-FILLER          PIC X(20).
