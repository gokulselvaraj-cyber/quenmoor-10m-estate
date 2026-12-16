      * ==================================================================
      * COPYBOOK : LIMH063Q - APAC1HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH063Q.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(10).
           05  LIMH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMH-UPDATED-TS            PIC X(26).
           05  LIMH-SETTLEMENT-DATE       PIC 9(8).
           05  LIMH-SETTLEMENT-DATE-R REDEFINES LIMH-SETTLEMENT-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMH-VESSEL-NAME           PIC X(40).
           05  LIMH-REMARKS               PIC X(120).
           05  LIMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMH-EXPIRY-DATE           PIC 9(8).
           05  LIMH-EXPIRY-DATE-R REDEFINES LIMH-EXPIRY-DATE.
               10  LIMH-YYYY  PIC 9(4).
               10  LIMH-MM    PIC 99.
               10  LIMH-DD    PIC 99.
           05  LIMH-CREATED-TS            PIC X(26).
           05  LIMH-FILLER          PIC X(30).
