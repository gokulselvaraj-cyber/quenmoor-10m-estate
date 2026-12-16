      * ==================================================================
      * COPYBOOK : INVI0003 - INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI0003.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-CREATED-TS            PIC X(26).
           05  INVI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVI-QUANTITY              PIC S9(9) COMP.
           05  INVI-PORT-OF-DISCHARGE     PIC X(5).
           05  INVI-INSURED-NAME          PIC X(60).
           05  INVI-UPDATED-TS            PIC X(26).
           05  INVI-FILLER          PIC X(19).
