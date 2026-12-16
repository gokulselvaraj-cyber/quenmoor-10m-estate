      * ==================================================================
      * COPYBOOK : CURF05CF - EMEA1FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF05CF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(12).
           05  CURF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURF-BROKER-REF            PIC X(14).
           05  CURF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-APPROVED-FLAG         PIC X.
           05  CURF-CARGO-CLASS           PIC X(4).
           05  CURF-SURVEYOR-REF          PIC X(12).
           05  CURF-FILLER          PIC X(31).
