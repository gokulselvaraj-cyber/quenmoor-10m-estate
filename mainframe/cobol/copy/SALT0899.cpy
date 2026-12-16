      * ==================================================================
      * COPYBOOK : SALT0899 - GULF1TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT0899.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(16).
           05  SALT-SURVEYOR-REF          PIC X(12).
           05  SALT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALT-CREATED-TS            PIC X(26).
           05  SALT-VESSEL-NAME           PIC X(40).
           05  SALT-CREATED-BY            PIC X(12).
           05  SALT-CONTACT-EMAIL         PIC X(80).
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-STATUS-CODE           PIC X(3).
           05  SALT-UPDATED-TS            PIC X(26).
           05  SALT-SETTLEMENT-DATE       PIC 9(8).
           05  SALT-SETTLEMENT-DATE-R REDEFINES SALT-SETTLEMENT-DATE.
               10  SALT-YYYY  PIC 9(4).
               10  SALT-MM    PIC 99.
               10  SALT-DD    PIC 99.
           05  SALT-FILLER          PIC X(37).
