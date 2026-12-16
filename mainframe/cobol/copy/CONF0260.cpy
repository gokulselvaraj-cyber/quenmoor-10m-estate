      * ==================================================================
      * COPYBOOK : CONF0260 - AMER FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF0260.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-SURVEYOR-REF          PIC X(12).
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-APPROVED-FLAG         PIC X.
           05  CONF-VOYAGE-REF            PIC X(16).
           05  CONF-PORT-OF-DISCHARGE     PIC X(5).
           05  CONF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-CONTACT-EMAIL         PIC X(80).
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-FILLER          PIC X(16).
