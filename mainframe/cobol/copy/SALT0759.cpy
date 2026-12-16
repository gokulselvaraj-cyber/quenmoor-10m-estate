      * ==================================================================
      * COPYBOOK : SALT0759 - NORDIC1TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT0759.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(16).
           05  SALT-APPROVED-FLAG         PIC X.
           05  SALT-INSURED-NAME          PIC X(60).
           05  SALT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-CREATED-TS            PIC X(26).
           05  SALT-CARGO-CLASS           PIC X(4).
           05  SALT-CREATED-BY            PIC X(12).
           05  SALT-BROKER-REF            PIC X(14).
           05  SALT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALT-FILLER          PIC X(37).
