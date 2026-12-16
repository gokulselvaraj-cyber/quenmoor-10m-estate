      * ==================================================================
      * COPYBOOK : CLAT07I1 - IBERIA1TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT07I1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAT-PORT-OF-LOADING       PIC X(5).
           05  CLAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-PRIORITY              PIC S9(9) COMP.
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-EXPIRY-DATE           PIC 9(8).
           05  CLAT-EXPIRY-DATE-R REDEFINES CLAT-EXPIRY-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-UPDATED-TS            PIC X(26).
           05  CLAT-FILLER          PIC X(17).
