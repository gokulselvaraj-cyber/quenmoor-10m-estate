      * ==================================================================
      * COPYBOOK : EXCH03A3 - IBERIA HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH03A3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-UPDATED-TS            PIC X(26).
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-CARGO-CLASS           PIC X(4).
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-FILLER          PIC X(19).
