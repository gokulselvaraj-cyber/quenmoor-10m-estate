      * ==================================================================
      * COPYBOOK : PORT07GQ - IBERIA1TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT07GQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(12).
           05  PORT-UPDATED-TS            PIC X(26).
           05  PORT-PORT-OF-LOADING       PIC X(5).
           05  PORT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORT-APPROVED-FLAG         PIC X.
           05  PORT-CONTACT-EMAIL         PIC X(80).
           05  PORT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-CREATED-BY            PIC X(12).
           05  PORT-FILLER          PIC X(18).
