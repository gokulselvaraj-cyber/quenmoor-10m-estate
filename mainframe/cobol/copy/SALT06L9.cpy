      * ==================================================================
      * COPYBOOK : SALT06L9 - AMER1TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT06L9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(10).
           05  SALT-EFFECTIVE-DATE        PIC 9(8).
           05  SALT-EFFECTIVE-DATE-R REDEFINES SALT-EFFECTIVE-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALT-STATUS-CODE           PIC X(3).
           05  SALT-CURRENCY-CODE         PIC X(3).
           05  SALT-EXPIRY-DATE           PIC 9(8).
           05  SALT-EXPIRY-DATE-R REDEFINES SALT-EXPIRY-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-PORT-OF-LOADING       PIC X(5).
           05  SALT-VESSEL-NAME           PIC X(40).
           05  SALT-FILLER          PIC X(37).
