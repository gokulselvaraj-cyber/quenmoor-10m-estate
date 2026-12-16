      * ==================================================================
      * COPYBOOK : RESI05XV - APAC1INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI05XV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(12).
           05  RESI-VOYAGE-REF            PIC X(16).
           05  RESI-PRIORITY              PIC S9(9) COMP.
           05  RESI-PORT-OF-LOADING       PIC X(5).
           05  RESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESI-CREATED-TS            PIC X(26).
           05  RESI-CARGO-CLASS           PIC X(4).
           05  RESI-INSURED-NAME          PIC X(60).
           05  RESI-REMARKS               PIC X(120).
           05  RESI-FILLER          PIC X(35).
