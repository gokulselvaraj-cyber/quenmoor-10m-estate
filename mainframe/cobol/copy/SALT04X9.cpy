      * ==================================================================
      * COPYBOOK : SALT04X9 - LEVANT TRANSIT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALT04X9.
           05  SALT-REC-TYPE        PIC X(2).
           05  SALT-SALVAGE-NO            PIC X(12).
           05  SALT-TRANSIT-REF           PIC X(16).
           05  SALT-UPDATED-TS            PIC X(26).
           05  SALT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALT-REMARKS               PIC X(120).
           05  SALT-LINE-COUNT            PIC S9(9) COMP.
           05  SALT-PRIORITY              PIC S9(9) COMP.
           05  SALT-QUANTITY              PIC S9(9) COMP.
           05  SALT-VOYAGE-REF            PIC X(16).
           05  SALT-BROKER-REF            PIC X(14).
           05  SALT-CREATED-BY            PIC X(12).
           05  SALT-COUNTRY-CODE          PIC X(2).
           05  SALT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALT-FILLER          PIC X(37).
