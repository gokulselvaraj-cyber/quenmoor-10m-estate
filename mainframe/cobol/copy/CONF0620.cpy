      * ==================================================================
      * COPYBOOK : CONF0620 - APAC1FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF0620.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-PERIL-CODE            PIC X(4).
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-FILLER          PIC X(16).
