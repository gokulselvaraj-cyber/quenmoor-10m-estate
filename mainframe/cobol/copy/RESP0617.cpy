      * ==================================================================
      * COPYBOOK : RESP0617 - APAC1PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP0617.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(10).
           05  RESP-LINE-COUNT            PIC S9(9) COMP.
           05  RESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESP-QUANTITY              PIC S9(9) COMP.
           05  RESP-VOYAGE-REF            PIC X(16).
           05  RESP-TREATY-REF            PIC X(12).
           05  RESP-SURVEYOR-REF          PIC X(12).
           05  RESP-FILLER          PIC X(35).
