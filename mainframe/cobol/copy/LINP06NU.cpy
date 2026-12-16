      * ==================================================================
      * COPYBOOK : LINP06NU - AMER1PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP06NU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(12).
           05  LINP-QUANTITY              PIC S9(9) COMP.
           05  LINP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINP-VESSEL-NAME           PIC X(40).
           05  LINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINP-LIEN-FLAG             PIC X.
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINP-FILLER          PIC X(34).
