      * ==================================================================
      * COPYBOOK : CONF050Y - EMEA1FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF050Y.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-VOYAGE-REF            PIC X(16).
           05  CONF-SURVEYOR-REF          PIC X(12).
           05  CONF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-CREATED-TS            PIC X(26).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-FILLER          PIC X(26).
