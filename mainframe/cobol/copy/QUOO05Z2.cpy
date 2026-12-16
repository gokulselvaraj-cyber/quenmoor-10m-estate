      * ==================================================================
      * COPYBOOK : QUOO05Z2 - APAC1OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO05Z2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(10).
           05  QUOO-UPDATED-TS            PIC X(26).
           05  QUOO-CARGO-CLASS           PIC X(4).
           05  QUOO-CANCELLED-FLAG        PIC X.
           05  QUOO-PRIORITY              PIC S9(9) COMP.
           05  QUOO-CURRENCY-CODE         PIC X(3).
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-CREATED-BY            PIC X(12).
           05  QUOO-STATUS-CODE           PIC X(3).
           05  QUOO-VESSEL-NAME           PIC X(40).
           05  QUOO-INSURED-NAME          PIC X(60).
           05  QUOO-FILLER          PIC X(30).
