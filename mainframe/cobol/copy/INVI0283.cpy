      * ==================================================================
      * COPYBOOK : INVI0283 - NORDIC INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI0283.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-VESSEL-NAME           PIC X(40).
           05  INVI-CURRENCY-CODE         PIC X(3).
           05  INVI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVI-COUNTRY-CODE          PIC X(2).
           05  INVI-PORT-OF-DISCHARGE     PIC X(5).
           05  INVI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVI-REMARKS               PIC X(120).
           05  INVI-PERIL-CODE            PIC X(4).
           05  INVI-VOYAGE-REF            PIC X(16).
           05  INVI-PRIORITY              PIC S9(9) COMP.
           05  INVI-STATUS-CODE           PIC X(3).
           05  INVI-FILLER          PIC X(19).
