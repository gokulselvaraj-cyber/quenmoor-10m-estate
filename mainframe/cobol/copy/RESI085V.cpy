      * ==================================================================
      * COPYBOOK : RESI085V - GULF1INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI085V.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(10).
           05  RESI-CANCELLED-FLAG        PIC X.
           05  RESI-SURVEYOR-REF          PIC X(12).
           05  RESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-PORT-OF-LOADING       PIC X(5).
           05  RESI-UPDATED-TS            PIC X(26).
           05  RESI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESI-BROKER-REF            PIC X(14).
           05  RESI-QUANTITY              PIC S9(9) COMP.
           05  RESI-VESSEL-NAME           PIC X(40).
           05  RESI-FILLER          PIC X(35).
