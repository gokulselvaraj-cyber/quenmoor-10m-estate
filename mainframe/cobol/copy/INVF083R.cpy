      * ==================================================================
      * COPYBOOK : INVF083R - GULF1FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF083R.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(16).
           05  INVF-CREATED-BY            PIC X(12).
           05  INVF-UPDATED-TS            PIC X(26).
           05  INVF-REMARKS               PIC X(120).
           05  INVF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVF-INSURED-NAME          PIC X(60).
           05  INVF-TREATY-REF            PIC X(12).
           05  INVF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVF-FILLER          PIC X(31).
