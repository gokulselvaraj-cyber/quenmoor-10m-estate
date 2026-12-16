      * ==================================================================
      * COPYBOOK : CONF014Y - APAC FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF014Y.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(16).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-EXPIRY-DATE           PIC 9(8).
           05  CONF-EXPIRY-DATE-R REDEFINES CONF-EXPIRY-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-PRIORITY              PIC S9(9) COMP.
           05  CONF-PORT-OF-DISCHARGE     PIC X(5).
           05  CONF-EFFECTIVE-DATE        PIC 9(8).
           05  CONF-EFFECTIVE-DATE-R REDEFINES CONF-EFFECTIVE-DATE.
               10  CONF-YYYY  PIC 9(4).
               10  CONF-MM    PIC 99.
               10  CONF-DD    PIC 99.
           05  CONF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONF-VOYAGE-REF            PIC X(16).
           05  CONF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONF-FILLER          PIC X(26).
