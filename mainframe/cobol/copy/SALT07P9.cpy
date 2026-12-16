      * ==================================================================
      * COPYBOOK : SALT07P9 - IBERIA1TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT07P9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(10).
           05  SALT-QUANTITY              PIC S9(9) COMP.
           05  SALT-EFFECTIVE-DATE        PIC 9(8).
           05  SALT-EFFECTIVE-DATE-R REDEFINES SALT-EFFECTIVE-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALT-COUNTRY-CODE          PIC X(2).
           05  SALT-PORT-OF-LOADING       PIC X(5).
           05  SALT-PERIL-CODE            PIC X(4).
           05  SALT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALT-VESSEL-NAME           PIC X(40).
           05  SALT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALT-FILLER          PIC X(37).
