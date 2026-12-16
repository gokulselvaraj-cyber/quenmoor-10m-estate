      * ==================================================================
      * COPYBOOK : SALT05H9 - EMEA1TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT05H9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(12).
           05  SALT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALT-EFFECTIVE-DATE        PIC 9(8).
           05  SALT-EFFECTIVE-DATE-R REDEFINES SALT-EFFECTIVE-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-LIEN-FLAG             PIC X.
           05  SALT-INSURED-NAME          PIC X(60).
           05  SALT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-CURRENCY-CODE         PIC X(3).
           05  SALT-UPDATED-TS            PIC X(26).
           05  SALT-SETTLEMENT-DATE       PIC 9(8).
           05  SALT-SETTLEMENT-DATE-R REDEFINES SALT-SETTLEMENT-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-REMARKS               PIC X(120).
           05  SALT-FILLER          PIC X(37).
