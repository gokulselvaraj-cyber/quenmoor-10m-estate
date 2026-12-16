      * ==================================================================
      * COPYBOOK : LIMH05JQ - EMEA1HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH05JQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(16).
           05  LIMH-CREATED-BY            PIC X(12).
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-PERIL-CODE            PIC X(4).
           05  LIMH-CONTACT-EMAIL         PIC X(80).
           05  LIMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMH-FILLER          PIC X(30).
