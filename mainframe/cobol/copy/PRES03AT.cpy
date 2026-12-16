      * ==================================================================
      * COPYBOOK : PRES03AT - IBERIA STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES03AT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(12).
           05  PRES-INSURED-NAME          PIC X(60).
           05  PRES-UPDATED-TS            PIC X(26).
           05  PRES-PORT-OF-LOADING       PIC X(5).
           05  PRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-LINE-COUNT            PIC S9(9) COMP.
           05  PRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRES-TREATY-REF            PIC X(12).
           05  PRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRES-FILLER          PIC X(21).
