      * ==================================================================
      * COPYBOOK : LEDP02FD - NORDIC PROJECT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDP02FD.
           05  LEDP-REC-TYPE        PIC X(2).
           05  LEDP-LEDGER-NO             PIC X(12).
           05  LEDP-PROJECT-REF           PIC X(10).
           05  LEDP-CONTACT-EMAIL         PIC X(80).
           05  LEDP-REMARKS               PIC X(120).
           05  LEDP-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDP-CREATED-TS            PIC X(26).
           05  LEDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDP-PORT-OF-LOADING       PIC X(5).
           05  LEDP-FILLER          PIC X(17).
