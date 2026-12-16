      * ==================================================================
      * COPYBOOK : INCP007P - PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP007P.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(16).
           05  INCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCP-BROKER-REF            PIC X(14).
           05  INCP-LINE-COUNT            PIC S9(9) COMP.
           05  INCP-LIEN-FLAG             PIC X.
           05  INCP-PRIORITY              PIC S9(9) COMP.
           05  INCP-PORT-OF-DISCHARGE     PIC X(5).
           05  INCP-VOYAGE-REF            PIC X(16).
           05  INCP-APPROVED-FLAG         PIC X.
           05  INCP-VESSEL-NAME           PIC X(40).
           05  INCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCP-PERIL-CODE            PIC X(4).
           05  INCP-CREATED-TS            PIC X(26).
           05  INCP-FILLER          PIC X(29).
