      * ==================================================================
      * COPYBOOK : SLIB01C5 - APAC BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB01C5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(10).
           05  SLIB-PRIORITY              PIC S9(9) COMP.
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIB-CURRENCY-CODE         PIC X(3).
           05  SLIB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-FILLER          PIC X(21).
