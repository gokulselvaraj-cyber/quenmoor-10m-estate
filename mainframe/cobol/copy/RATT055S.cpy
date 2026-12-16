      * ==================================================================
      * COPYBOOK : RATT055S - EMEA1TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT055S.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(12).
           05  RATT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATT-LINE-COUNT            PIC S9(9) COMP.
           05  RATT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATT-CANCELLED-FLAG        PIC X.
           05  RATT-APPROVED-FLAG         PIC X.
           05  RATT-REMARKS               PIC X(120).
           05  RATT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATT-TREATY-REF            PIC X(12).
           05  RATT-FILLER          PIC X(32).
