      * ==================================================================
      * COPYBOOK : PORT01CQ - APAC TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT01CQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(10).
           05  PORT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-SURVEYOR-REF          PIC X(12).
           05  PORT-TREATY-REF            PIC X(12).
           05  PORT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORT-CANCELLED-FLAG        PIC X.
           05  PORT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORT-QUANTITY              PIC S9(9) COMP.
           05  PORT-CREATED-TS            PIC X(26).
           05  PORT-CONTACT-EMAIL         PIC X(80).
           05  PORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORT-INSURED-NAME          PIC X(60).
           05  PORT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-FILLER          PIC X(18).
