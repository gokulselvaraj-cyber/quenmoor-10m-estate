      * ==================================================================
      * COPYBOOK : SLIS07RT - IBERIA1STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS07RT.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(12).
           05  SLIS-PERIL-CODE            PIC X(4).
           05  SLIS-REMARKS               PIC X(120).
           05  SLIS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIS-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIS-VESSEL-NAME           PIC X(40).
           05  SLIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-FILLER          PIC X(33).
