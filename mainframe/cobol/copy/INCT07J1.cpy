      * ==================================================================
      * COPYBOOK : INCT07J1 - IBERIA1TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT07J1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(16).
           05  INCT-BROKER-REF            PIC X(14).
           05  INCT-VOYAGE-REF            PIC X(16).
           05  INCT-PORT-OF-LOADING       PIC X(5).
           05  INCT-LINE-COUNT            PIC S9(9) COMP.
           05  INCT-TREATY-REF            PIC X(12).
           05  INCT-QUANTITY              PIC S9(9) COMP.
           05  INCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCT-PORT-OF-DISCHARGE     PIC X(5).
           05  INCT-FILLER          PIC X(29).
