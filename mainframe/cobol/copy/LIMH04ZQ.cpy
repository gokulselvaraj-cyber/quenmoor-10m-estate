      * ==================================================================
      * COPYBOOK : LIMH04ZQ - LEVANT HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH04ZQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(12).
           05  LIMH-UPDATED-TS            PIC X(26).
           05  LIMH-BROKER-REF            PIC X(14).
           05  LIMH-CONTACT-EMAIL         PIC X(80).
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-CURRENCY-CODE         PIC X(3).
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-PERIL-CODE            PIC X(4).
           05  LIMH-REMARKS               PIC X(120).
           05  LIMH-FILLER          PIC X(30).
