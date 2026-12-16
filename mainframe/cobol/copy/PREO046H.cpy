      * ==================================================================
      * COPYBOOK : PREO046H - BALTIC OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO046H.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(10).
           05  PREO-PRIORITY              PIC S9(9) COMP.
           05  PREO-CURRENCY-CODE         PIC X(3).
           05  PREO-CREATED-TS            PIC X(26).
           05  PREO-BROKER-REF            PIC X(14).
           05  PREO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-LINE-COUNT            PIC S9(9) COMP.
           05  PREO-QUANTITY              PIC S9(9) COMP.
           05  PREO-PORT-OF-LOADING       PIC X(5).
           05  PREO-STATUS-CODE           PIC X(3).
           05  PREO-FILLER          PIC X(33).
