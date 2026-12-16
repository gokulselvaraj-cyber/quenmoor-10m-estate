      * ==================================================================
      * COPYBOOK : SALT04D9 - BALTIC TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT04D9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(12).
           05  SALT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALT-UPDATED-TS            PIC X(26).
           05  SALT-CREATED-BY            PIC X(12).
           05  SALT-PERIL-CODE            PIC X(4).
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-REMARKS               PIC X(120).
           05  SALT-PORT-OF-LOADING       PIC X(5).
           05  SALT-FILLER          PIC X(37).
