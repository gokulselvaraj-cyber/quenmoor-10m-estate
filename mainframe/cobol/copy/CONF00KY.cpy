      * ==================================================================
      * COPYBOOK : CONF00KY - EMEA FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF00KY.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-VESSEL-NAME           PIC X(40).
           05  CONF-PRIORITY              PIC S9(9) COMP.
           05  CONF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-FILLER          PIC X(26).
