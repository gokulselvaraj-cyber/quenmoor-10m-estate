      * ==================================================================
      * COPYBOOK : SALF07A9 - IBERIA1FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF07A9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(10).
           05  SALF-CONTACT-EMAIL         PIC X(80).
           05  SALF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALF-QUANTITY              PIC S9(9) COMP.
           05  SALF-VESSEL-NAME           PIC X(40).
           05  SALF-PORT-OF-LOADING       PIC X(5).
           05  SALF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALF-FILLER          PIC X(25).
