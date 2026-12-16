      * ==================================================================
      * COPYBOOK : LEDT082P - GULF1TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT082P.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(10).
           05  LEDT-CREATED-TS            PIC X(26).
           05  LEDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDT-CONTACT-EMAIL         PIC X(80).
           05  LEDT-SURVEYOR-REF          PIC X(12).
           05  LEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDT-CARGO-CLASS           PIC X(4).
           05  LEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDT-APPROVED-FLAG         PIC X.
           05  LEDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDT-FILLER          PIC X(17).
