      * ==================================================================
      * COPYBOOK : CONF03CY - GULF FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF03CY.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(12).
           05  CONF-VOYAGE-REF            PIC X(16).
           05  CONF-PORT-OF-LOADING       PIC X(5).
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONF-COUNTRY-CODE          PIC X(2).
           05  CONF-SETTLEMENT-DATE       PIC 9(8).
           05  CONF-SETTLEMENT-DATE-R REDEFINES CONF-SETTLEMENT-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-FILLER          PIC X(26).
