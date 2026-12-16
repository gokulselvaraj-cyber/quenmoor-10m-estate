      * ==================================================================
      * COPYBOOK : EXCB07JF - IBERIA1BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB07JF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-CARGO-CLASS           PIC X(4).
           05  EXCB-PERIL-CODE            PIC X(4).
           05  EXCB-REMARKS               PIC X(120).
           05  EXCB-TREATY-REF            PIC X(12).
           05  EXCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-SURVEYOR-REF          PIC X(12).
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-FILLER          PIC X(19).
