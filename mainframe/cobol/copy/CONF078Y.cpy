      * ==================================================================
      * COPYBOOK : CONF078Y - IBERIA1FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF078Y.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-COUNTRY-CODE          PIC X(2).
           05  CONF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-PORT-OF-DISCHARGE     PIC X(5).
           05  CONF-REMARKS               PIC X(120).
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-CONTACT-EMAIL         PIC X(80).
           05  CONF-BROKER-REF            PIC X(14).
           05  CONF-FILLER          PIC X(26).
