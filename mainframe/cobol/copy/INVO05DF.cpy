      * ==================================================================
      * COPYBOOK : INVO05DF - EMEA1OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO05DF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(10).
           05  INVO-LIEN-FLAG             PIC X.
           05  INVO-VESSEL-NAME           PIC X(40).
           05  INVO-STATUS-CODE           PIC X(3).
           05  INVO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVO-CURRENCY-CODE         PIC X(3).
           05  INVO-REMARKS               PIC X(120).
           05  INVO-TREATY-REF            PIC X(12).
           05  INVO-CONTACT-EMAIL         PIC X(80).
           05  INVO-FILLER          PIC X(19).
