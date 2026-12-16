      * ==================================================================
      * COPYBOOK : DOCB023O - AMER BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB023O.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(10).
           05  DOCB-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCB-STATUS-CODE           PIC X(3).
           05  DOCB-APPROVED-FLAG         PIC X.
           05  DOCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCB-EXPIRY-DATE           PIC 9(8).
           05  DOCB-EXPIRY-DATE-R REDEFINES DOCB-EXPIRY-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-CURRENCY-CODE         PIC X(3).
           05  DOCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCB-FILLER          PIC X(28).
