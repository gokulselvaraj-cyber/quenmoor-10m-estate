      * ==================================================================
      * COPYBOOK : INVI0503 - EMEA1INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI0503.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(16).
           05  INVI-PRIORITY              PIC S9(9) COMP.
           05  INVI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVI-CREATED-TS            PIC X(26).
           05  INVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVI-CREATED-BY            PIC X(12).
           05  INVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVI-COUNTRY-CODE          PIC X(2).
           05  INVI-BROKER-REF            PIC X(14).
           05  INVI-FILLER          PIC X(19).
