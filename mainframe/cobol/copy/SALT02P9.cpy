      * ==================================================================
      * COPYBOOK : SALT02P9 - NORDIC TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT02P9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(12).
           05  SALT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALT-LIEN-FLAG             PIC X.
           05  SALT-CURRENCY-CODE         PIC X(3).
           05  SALT-TREATY-REF            PIC X(12).
           05  SALT-PORT-OF-LOADING       PIC X(5).
           05  SALT-COUNTRY-CODE          PIC X(2).
           05  SALT-CREATED-TS            PIC X(26).
           05  SALT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-STATUS-CODE           PIC X(3).
           05  SALT-FILLER          PIC X(37).
