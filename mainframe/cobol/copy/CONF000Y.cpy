      * ==================================================================
      * COPYBOOK : CONF000Y - FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF000Y.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-VESSEL-NAME           PIC X(40).
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-CARGO-CLASS           PIC X(4).
           05  CONF-COUNTRY-CODE          PIC X(2).
           05  CONF-PERIL-CODE            PIC X(4).
           05  CONF-PORT-OF-DISCHARGE     PIC X(5).
           05  CONF-FILLER          PIC X(26).
