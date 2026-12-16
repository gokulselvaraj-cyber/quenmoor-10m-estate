      * ==================================================================
      * COPYBOOK : INVI0143 - APAC INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI0143.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(10).
           05  INVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVI-QUANTITY              PIC S9(9) COMP.
           05  INVI-CARGO-CLASS           PIC X(4).
           05  INVI-TREATY-REF            PIC X(12).
           05  INVI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVI-PRIORITY              PIC S9(9) COMP.
           05  INVI-VOYAGE-REF            PIC X(16).
           05  INVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVI-CONTACT-EMAIL         PIC X(80).
           05  INVI-CREATED-TS            PIC X(26).
           05  INVI-FILLER          PIC X(19).
