      * ==================================================================
      * COPYBOOK : VOYB037C - IBERIA BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB037C.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(16).
           05  VOYB-CREATED-BY            PIC X(12).
           05  VOYB-UPDATED-TS            PIC X(26).
           05  VOYB-APPROVED-FLAG         PIC X.
           05  VOYB-VESSEL-NAME           PIC X(40).
           05  VOYB-CONTACT-EMAIL         PIC X(80).
           05  VOYB-CARGO-CLASS           PIC X(4).
           05  VOYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-SETTLEMENT-DATE       PIC 9(8).
           05  VOYB-SETTLEMENT-DATE-R REDEFINES VOYB-SETTLEMENT-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-PERIL-CODE            PIC X(4).
           05  VOYB-FILLER          PIC X(16).
