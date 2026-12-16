      * ==================================================================
      * COPYBOOK : SETT01VR - AMER TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT01VR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-CREATED-TS            PIC X(26).
           05  SETT-CREATED-BY            PIC X(12).
           05  SETT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-PORT-OF-LOADING       PIC X(5).
           05  SETT-SURVEYOR-REF          PIC X(12).
           05  SETT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETT-BROKER-REF            PIC X(14).
           05  SETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETT-FILLER          PIC X(31).
