      * ==================================================================
      * COPYBOOK : COMM07LU - IBERIA1MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM07LU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(12).
           05  COMM-CONTACT-EMAIL         PIC X(80).
           05  COMM-STATUS-CODE           PIC X(3).
           05  COMM-SURVEYOR-REF          PIC X(12).
           05  COMM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMM-CANCELLED-FLAG        PIC X.
           05  COMM-PORT-OF-DISCHARGE     PIC X(5).
           05  COMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMM-LIEN-FLAG             PIC X.
           05  COMM-PRIORITY              PIC S9(9) COMP.
           05  COMM-FILLER          PIC X(34).
