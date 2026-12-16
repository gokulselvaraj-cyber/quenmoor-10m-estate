      * ==================================================================
      * COPYBOOK : PORH03AQ - IBERIA HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH03AQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(10).
           05  PORH-CURRENCY-CODE         PIC X(3).
           05  PORH-CONTACT-EMAIL         PIC X(80).
           05  PORH-COUNTRY-CODE          PIC X(2).
           05  PORH-QUANTITY              PIC S9(9) COMP.
           05  PORH-VOYAGE-REF            PIC X(16).
           05  PORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORH-CREATED-TS            PIC X(26).
           05  PORH-FILLER          PIC X(18).
