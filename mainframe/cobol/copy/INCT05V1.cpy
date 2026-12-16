      * ==================================================================
      * COPYBOOK : INCT05V1 - APAC1TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT05V1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(10).
           05  INCT-REMARKS               PIC X(120).
           05  INCT-VOYAGE-REF            PIC X(16).
           05  INCT-STATUS-CODE           PIC X(3).
           05  INCT-CARGO-CLASS           PIC X(4).
           05  INCT-PORT-OF-DISCHARGE     PIC X(5).
           05  INCT-VESSEL-NAME           PIC X(40).
           05  INCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-SURVEYOR-REF          PIC X(12).
           05  INCT-FILLER          PIC X(29).
