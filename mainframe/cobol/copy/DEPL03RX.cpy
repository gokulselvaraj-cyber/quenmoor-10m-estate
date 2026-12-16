      * ==================================================================
      * COPYBOOK : DEPL03RX - GULF LIABILITY DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPL03RX.
           05  DEPL-REC-TYPE        PIC X(2).
           05  DEPL-DEPOT-NO              PIC X(12).
           05  DEPL-LIABILITY-REF         PIC X(16).
           05  DEPL-CARGO-CLASS           PIC X(4).
           05  DEPL-PRIORITY              PIC S9(9) COMP.
           05  DEPL-STATUS-CODE           PIC X(3).
           05  DEPL-UPDATED-TS            PIC X(26).
           05  DEPL-PORT-OF-LOADING       PIC X(5).
           05  DEPL-INSURED-NAME          PIC X(60).
           05  DEPL-BROKER-REF            PIC X(14).
           05  DEPL-VOYAGE-REF            PIC X(16).
           05  DEPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPL-REMARKS               PIC X(120).
           05  DEPL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPL-FILLER          PIC X(37).
