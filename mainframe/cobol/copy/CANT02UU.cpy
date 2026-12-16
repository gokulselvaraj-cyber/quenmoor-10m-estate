      * ==================================================================
      * COPYBOOK : CANT02UU - IBERIA TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT02UU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(16).
           05  CANT-CARGO-CLASS           PIC X(4).
           05  CANT-CURRENCY-CODE         PIC X(3).
           05  CANT-CONTACT-EMAIL         PIC X(80).
           05  CANT-INSURED-NAME          PIC X(60).
           05  CANT-STATUS-CODE           PIC X(3).
           05  CANT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-CREATED-TS            PIC X(26).
           05  CANT-QUANTITY              PIC S9(9) COMP.
           05  CANT-PERIL-CODE            PIC X(4).
           05  CANT-FILLER          PIC X(22).
