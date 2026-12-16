      * ==================================================================
      * COPYBOOK : INCP06VP - NORDIC1PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP06VP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(10).
           05  INCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-PERIL-CODE            PIC X(4).
           05  INCP-CARGO-CLASS           PIC X(4).
           05  INCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCP-LINE-COUNT            PIC S9(9) COMP.
           05  INCP-CREATED-BY            PIC X(12).
           05  INCP-TREATY-REF            PIC X(12).
           05  INCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCP-FILLER          PIC X(29).
