      * ==================================================================
      * COPYBOOK : INVO04TF - LEVANT OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO04TF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(16).
           05  INVO-CURRENCY-CODE         PIC X(3).
           05  INVO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVO-STATUS-CODE           PIC X(3).
           05  INVO-CONTACT-EMAIL         PIC X(80).
           05  INVO-UPDATED-TS            PIC X(26).
           05  INVO-PORT-OF-LOADING       PIC X(5).
           05  INVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVO-CANCELLED-FLAG        PIC X.
           05  INVO-PERIL-CODE            PIC X(4).
           05  INVO-COUNTRY-CODE          PIC X(2).
           05  INVO-FILLER          PIC X(19).
