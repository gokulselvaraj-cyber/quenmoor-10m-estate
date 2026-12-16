      * ==================================================================
      * COPYBOOK : CONF01M0 - APAC FLEET CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF01M0.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONDITION-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONF-QUANTITY              PIC S9(9) COMP.
           05  CONF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-TREATY-REF            PIC X(12).
           05  CONF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-FILLER          PIC X(16).
