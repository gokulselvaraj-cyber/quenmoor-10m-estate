      * ==================================================================
      * COPYBOOK : INVF06ZR - NORDIC1FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF06ZR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(16).
           05  INVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVF-STATUS-CODE           PIC X(3).
           05  INVF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVF-PRIORITY              PIC S9(9) COMP.
           05  INVF-SURVEYOR-REF          PIC X(12).
           05  INVF-VESSEL-NAME           PIC X(40).
           05  INVF-CURRENCY-CODE         PIC X(3).
           05  INVF-PORT-OF-DISCHARGE     PIC X(5).
           05  INVF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVF-CREATED-TS            PIC X(26).
           05  INVF-FILLER          PIC X(31).
