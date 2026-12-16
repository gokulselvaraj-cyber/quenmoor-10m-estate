      * ==================================================================
      * COPYBOOK : SETB0833 - GULF1BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB0833.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(10).
           05  SETB-REMARKS               PIC X(120).
           05  SETB-VESSEL-NAME           PIC X(40).
           05  SETB-CONTACT-EMAIL         PIC X(80).
           05  SETB-INSURED-NAME          PIC X(60).
           05  SETB-VOYAGE-REF            PIC X(16).
           05  SETB-CARGO-CLASS           PIC X(4).
           05  SETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETB-UPDATED-TS            PIC X(26).
           05  SETB-PRIORITY              PIC S9(9) COMP.
           05  SETB-COUNTRY-CODE          PIC X(2).
           05  SETB-FILLER          PIC X(31).
