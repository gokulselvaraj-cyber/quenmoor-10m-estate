      * ==================================================================
      * COPYBOOK : QUOO05F2 - EMEA1OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO05F2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(16).
           05  QUOO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOO-BROKER-REF            PIC X(14).
           05  QUOO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOO-SETTLEMENT-DATE       PIC 9(8).
           05  QUOO-SETTLEMENT-DATE-R REDEFINES QUOO-SETTLEMENT-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-STATUS-CODE           PIC X(3).
           05  QUOO-CURRENCY-CODE         PIC X(3).
           05  QUOO-PRIORITY              PIC S9(9) COMP.
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-QUANTITY              PIC S9(9) COMP.
           05  QUOO-PORT-OF-LOADING       PIC X(5).
           05  QUOO-APPROVED-FLAG         PIC X.
           05  QUOO-CREATED-BY            PIC X(12).
           05  QUOO-FILLER          PIC X(30).
