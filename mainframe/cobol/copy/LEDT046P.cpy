      * ==================================================================
      * COPYBOOK : LEDT046P - BALTIC TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT046P.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(12).
           05  LEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDT-CREATED-TS            PIC X(26).
           05  LEDT-TREATY-REF            PIC X(12).
           05  LEDT-COUNTRY-CODE          PIC X(2).
           05  LEDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDT-FILLER          PIC X(17).
