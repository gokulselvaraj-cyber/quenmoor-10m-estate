      * ==================================================================
      * COPYBOOK : INVI03C3 - GULF INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI03C3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(10).
           05  INVI-VOYAGE-REF            PIC X(16).
           05  INVI-REMARKS               PIC X(120).
           05  INVI-INSURED-NAME          PIC X(60).
           05  INVI-CREATED-TS            PIC X(26).
           05  INVI-PRIORITY              PIC S9(9) COMP.
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-BROKER-REF            PIC X(14).
           05  INVI-FILLER          PIC X(19).
