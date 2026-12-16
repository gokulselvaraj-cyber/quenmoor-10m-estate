      * ==================================================================
      * COPYBOOK : SLIP06PH - NORDIC1PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP06PH.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(16).
           05  SLIP-CARGO-CLASS           PIC X(4).
           05  SLIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIP-LIEN-FLAG             PIC X.
           05  SLIP-REMARKS               PIC X(120).
           05  SLIP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIP-VOYAGE-REF            PIC X(16).
           05  SLIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIP-BROKER-REF            PIC X(14).
           05  SLIP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIP-SURVEYOR-REF          PIC X(12).
           05  SLIP-FILLER          PIC X(21).
