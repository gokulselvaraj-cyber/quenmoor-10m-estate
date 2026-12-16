      * ==================================================================
      * COPYBOOK : DEPB06OX - NORDIC1BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB06OX.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(10).
           05  DEPB-UPDATED-TS            PIC X(26).
           05  DEPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPB-CURRENCY-CODE         PIC X(3).
           05  DEPB-CREATED-BY            PIC X(12).
           05  DEPB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPB-PERIL-CODE            PIC X(4).
           05  DEPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPB-REMARKS               PIC X(120).
           05  DEPB-STATUS-CODE           PIC X(3).
           05  DEPB-FILLER          PIC X(25).
