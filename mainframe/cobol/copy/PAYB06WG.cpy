      * ==================================================================
      * COPYBOOK : PAYB06WG - NORDIC1BROKER PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYB06WG.
           05  PAYB-REC-TYPE        PIC X(2).
           05  PAYB-PAYMENT-NO            PIC X(12).
           05  PAYB-BROKER-REF            PIC X(12).
           05  PAYB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYB-COUNTRY-CODE          PIC X(2).
           05  PAYB-STATUS-CODE           PIC X(3).
           05  PAYB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PAYB-VOYAGE-REF            PIC X(16).
           05  PAYB-PRIORITY              PIC S9(9) COMP.
           05  PAYB-FILLER          PIC X(32).
