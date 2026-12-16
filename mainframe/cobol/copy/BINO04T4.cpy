      * ==================================================================
      * COPYBOOK : BINO04T4 - LEVANT OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO04T4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-CONTACT-EMAIL         PIC X(80).
           05  BINO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINO-TREATY-REF            PIC X(12).
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-CREATED-TS            PIC X(26).
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-CURRENCY-CODE         PIC X(3).
           05  BINO-CARGO-CLASS           PIC X(4).
           05  BINO-VOYAGE-REF            PIC X(16).
           05  BINO-FILLER          PIC X(32).
