      * ==================================================================
      * COPYBOOK : CONF02Q0 - NORDIC FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF02Q0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-CREATED-TS            PIC X(26).
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-PORT-OF-DISCHARGE     PIC X(5).
           05  CONF-CONTACT-EMAIL         PIC X(80).
           05  CONF-LIEN-FLAG             PIC X.
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-FILLER          PIC X(16).
