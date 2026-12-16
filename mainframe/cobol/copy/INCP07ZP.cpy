      * ==================================================================
      * COPYBOOK : INCP07ZP - GULF1PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP07ZP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(10).
           05  INCP-REMARKS               PIC X(120).
           05  INCP-CARGO-CLASS           PIC X(4).
           05  INCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCP-PORT-OF-LOADING       PIC X(5).
           05  INCP-PORT-OF-DISCHARGE     PIC X(5).
           05  INCP-EXPIRY-DATE           PIC 9(8).
           05  INCP-EXPIRY-DATE-R REDEFINES INCP-EXPIRY-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-FILLER          PIC X(29).
