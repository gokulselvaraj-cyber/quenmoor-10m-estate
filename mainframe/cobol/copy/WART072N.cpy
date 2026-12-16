      * ==================================================================
      * COPYBOOK : WART072N - NORDIC1TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART072N.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(10).
           05  WART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WART-PORT-OF-DISCHARGE     PIC X(5).
           05  WART-INSURED-NAME          PIC X(60).
           05  WART-CREATED-BY            PIC X(12).
           05  WART-SURVEYOR-REF          PIC X(12).
           05  WART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WART-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WART-FILLER          PIC X(39).
