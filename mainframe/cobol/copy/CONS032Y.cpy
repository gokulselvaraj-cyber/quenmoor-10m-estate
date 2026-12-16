      * ==================================================================
      * COPYBOOK : CONS032Y - IBERIA STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS032Y.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-CONTACT-EMAIL         PIC X(80).
           05  CONS-UPDATED-TS            PIC X(26).
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-BROKER-REF            PIC X(14).
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONS-INSURED-NAME          PIC X(60).
           05  CONS-PORT-OF-LOADING       PIC X(5).
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-FILLER          PIC X(26).
