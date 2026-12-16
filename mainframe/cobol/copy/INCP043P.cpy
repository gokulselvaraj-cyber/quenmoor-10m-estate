      * ==================================================================
      * COPYBOOK : INCP043P - BALTIC PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP043P.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(12).
           05  INCP-CREATED-TS            PIC X(26).
           05  INCP-BROKER-REF            PIC X(14).
           05  INCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCP-PERIL-CODE            PIC X(4).
           05  INCP-CREATED-BY            PIC X(12).
           05  INCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCP-CONTACT-EMAIL         PIC X(80).
           05  INCP-FILLER          PIC X(29).
