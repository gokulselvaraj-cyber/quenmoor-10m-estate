      * ==================================================================
      * COPYBOOK : SURF06EG - AMER1FLEET SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURF06EG.
           05  SURF-REC-TYPE        PIC X(2).
           05  SURF-SURVEYOR-NO           PIC X(12).
           05  SURF-FLEET-REF             PIC X(12).
           05  SURF-CONTACT-EMAIL         PIC X(80).
           05  SURF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURF-PORT-OF-DISCHARGE     PIC X(5).
           05  SURF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURF-CANCELLED-FLAG        PIC X.
           05  SURF-REMARKS               PIC X(120).
           05  SURF-CARGO-CLASS           PIC X(4).
           05  SURF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURF-FILLER          PIC X(32).
