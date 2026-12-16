      * ==================================================================
      * COPYBOOK : RATT04LS - LEVANT TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT04LS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(16).
           05  RATT-CREATED-BY            PIC X(12).
           05  RATT-VOYAGE-REF            PIC X(16).
           05  RATT-STATUS-CODE           PIC X(3).
           05  RATT-PRIORITY              PIC S9(9) COMP.
           05  RATT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATT-CREATED-TS            PIC X(26).
           05  RATT-CONTACT-EMAIL         PIC X(80).
           05  RATT-FILLER          PIC X(32).
