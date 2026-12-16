      * ==================================================================
      * COPYBOOK : SALT0399 - IBERIA TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT0399.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(16).
           05  SALT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALT-REMARKS               PIC X(120).
           05  SALT-EXPIRY-DATE           PIC 9(8).
           05  SALT-EXPIRY-DATE-R REDEFINES SALT-EXPIRY-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-STATUS-CODE           PIC X(3).
           05  SALT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-PRIORITY              PIC S9(9) COMP.
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-CANCELLED-FLAG        PIC X.
           05  SALT-CURRENCY-CODE         PIC X(3).
           05  SALT-BROKER-REF            PIC X(14).
           05  SALT-FILLER          PIC X(37).
