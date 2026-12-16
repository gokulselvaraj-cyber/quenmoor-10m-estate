      * ==================================================================
      * COPYBOOK : SALT0119 - EMEA TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT0119.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(10).
           05  SALT-INSURED-NAME          PIC X(60).
           05  SALT-SURVEYOR-REF          PIC X(12).
           05  SALT-CANCELLED-FLAG        PIC X.
           05  SALT-BROKER-REF            PIC X(14).
           05  SALT-CREATED-BY            PIC X(12).
           05  SALT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-EXPIRY-DATE           PIC 9(8).
           05  SALT-EXPIRY-DATE-R REDEFINES SALT-EXPIRY-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-APPROVED-FLAG         PIC X.
           05  SALT-PORT-OF-DISCHARGE     PIC X(5).
           05  SALT-PERIL-CODE            PIC X(4).
           05  SALT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALT-FILLER          PIC X(37).
