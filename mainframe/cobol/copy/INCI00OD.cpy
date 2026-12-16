      * ==================================================================
      * COPYBOOK : INCI00OD - EMEA INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI00OD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(16).
           05  INCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCI-STATUS-CODE           PIC X(3).
           05  INCI-CREATED-TS            PIC X(26).
           05  INCI-VOYAGE-REF            PIC X(16).
           05  INCI-PORT-OF-DISCHARGE     PIC X(5).
           05  INCI-CONTACT-EMAIL         PIC X(80).
           05  INCI-VESSEL-NAME           PIC X(40).
           05  INCI-CURRENCY-CODE         PIC X(3).
           05  INCI-FILLER          PIC X(29).
