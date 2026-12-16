      * ==================================================================
      * COPYBOOK : SALT00H9 - TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT00H9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(12).
           05  SALT-CREATED-TS            PIC X(26).
           05  SALT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALT-TREATY-REF            PIC X(12).
           05  SALT-EFFECTIVE-DATE        PIC 9(8).
           05  SALT-EFFECTIVE-DATE-R REDEFINES SALT-EFFECTIVE-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALT-EXPIRY-DATE           PIC 9(8).
           05  SALT-EXPIRY-DATE-R REDEFINES SALT-EXPIRY-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-FILLER          PIC X(37).
