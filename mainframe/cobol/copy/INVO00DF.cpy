      * ==================================================================
      * COPYBOOK : INVO00DF - OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO00DF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(10).
           05  INVO-VOYAGE-REF            PIC X(16).
           05  INVO-SURVEYOR-REF          PIC X(12).
           05  INVO-PRIORITY              PIC S9(9) COMP.
           05  INVO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVO-CANCELLED-FLAG        PIC X.
           05  INVO-VESSEL-NAME           PIC X(40).
           05  INVO-FILLER          PIC X(19).
