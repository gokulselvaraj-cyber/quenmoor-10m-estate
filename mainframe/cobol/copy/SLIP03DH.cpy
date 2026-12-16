      * ==================================================================
      * COPYBOOK : SLIP03DH - GULF PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP03DH.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(10).
           05  SLIP-BROKER-REF            PIC X(14).
           05  SLIP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIP-STATUS-CODE           PIC X(3).
           05  SLIP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIP-LINE-COUNT            PIC S9(9) COMP.
           05  SLIP-COUNTRY-CODE          PIC X(2).
           05  SLIP-UPDATED-TS            PIC X(26).
           05  SLIP-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIP-FILLER          PIC X(21).
