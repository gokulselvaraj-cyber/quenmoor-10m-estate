      * ==================================================================
      * COPYBOOK : RESI035V - IBERIA INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI035V.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(16).
           05  RESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-BROKER-REF            PIC X(14).
           05  RESI-CREATED-TS            PIC X(26).
           05  RESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-PORT-OF-LOADING       PIC X(5).
           05  RESI-COUNTRY-CODE          PIC X(2).
           05  RESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESI-FILLER          PIC X(35).
