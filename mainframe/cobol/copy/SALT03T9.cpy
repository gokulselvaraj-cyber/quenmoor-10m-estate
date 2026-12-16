      * ==================================================================
      * COPYBOOK : SALT03T9 - GULF TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT03T9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(12).
           05  SALT-PERIL-CODE            PIC X(4).
           05  SALT-LINE-COUNT            PIC S9(9) COMP.
           05  SALT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALT-SURVEYOR-REF          PIC X(12).
           05  SALT-CONTACT-EMAIL         PIC X(80).
           05  SALT-SETTLEMENT-DATE       PIC 9(8).
           05  SALT-SETTLEMENT-DATE-R REDEFINES SALT-SETTLEMENT-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-EFFECTIVE-DATE        PIC 9(8).
           05  SALT-EFFECTIVE-DATE-R REDEFINES SALT-EFFECTIVE-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-COUNTRY-CODE          PIC X(2).
           05  SALT-FILLER          PIC X(37).
