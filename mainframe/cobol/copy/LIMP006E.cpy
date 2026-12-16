      * ==================================================================
      * COPYBOOK : LIMP006E - PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP006E.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(12).
           05  LIMP-LINE-COUNT            PIC S9(9) COMP.
           05  LIMP-PRIORITY              PIC S9(9) COMP.
           05  LIMP-CANCELLED-FLAG        PIC X.
           05  LIMP-SURVEYOR-REF          PIC X(12).
           05  LIMP-VOYAGE-REF            PIC X(16).
           05  LIMP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMP-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMP-FILLER          PIC X(30).
