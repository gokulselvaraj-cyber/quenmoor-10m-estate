      * ==================================================================
      * COPYBOOK : INVO035F - IBERIA OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO035F.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(12).
           05  INVO-INSURED-NAME          PIC X(60).
           05  INVO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVO-REMARKS               PIC X(120).
           05  INVO-APPROVED-FLAG         PIC X.
           05  INVO-PORT-OF-LOADING       PIC X(5).
           05  INVO-EXPIRY-DATE           PIC 9(8).
           05  INVO-EXPIRY-DATE-R REDEFINES INVO-EXPIRY-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-PRIORITY              PIC S9(9) COMP.
           05  INVO-TREATY-REF            PIC X(12).
           05  INVO-FILLER          PIC X(19).
