      * ==================================================================
      * COPYBOOK : SALT01L9 - APAC TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT01L9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(12).
           05  SALT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-APPROVED-FLAG         PIC X.
           05  SALT-PORT-OF-LOADING       PIC X(5).
           05  SALT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-CARGO-CLASS           PIC X(4).
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-LIEN-FLAG             PIC X.
           05  SALT-FILLER          PIC X(37).
