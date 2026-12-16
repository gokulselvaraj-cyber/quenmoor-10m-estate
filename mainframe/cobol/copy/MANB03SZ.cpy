      * ==================================================================
      * COPYBOOK : MANB03SZ - GULF BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB03SZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(10).
           05  MANB-PERIL-CODE            PIC X(4).
           05  MANB-CARGO-CLASS           PIC X(4).
           05  MANB-QUANTITY              PIC S9(9) COMP.
           05  MANB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANB-CREATED-TS            PIC X(26).
           05  MANB-STATUS-CODE           PIC X(3).
           05  MANB-APPROVED-FLAG         PIC X.
           05  MANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANB-FILLER          PIC X(27).
