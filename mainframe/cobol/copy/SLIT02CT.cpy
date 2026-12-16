      * ==================================================================
      * COPYBOOK : SLIT02CT - NORDIC TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT02CT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(12).
           05  SLIT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-TREATY-REF            PIC X(12).
           05  SLIT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-SURVEYOR-REF          PIC X(12).
           05  SLIT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIT-CREATED-BY            PIC X(12).
           05  SLIT-LINE-COUNT            PIC S9(9) COMP.
           05  SLIT-FILLER          PIC X(21).
