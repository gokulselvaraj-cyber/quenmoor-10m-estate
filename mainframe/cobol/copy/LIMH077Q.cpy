      * ==================================================================
      * COPYBOOK : LIMH077Q - NORDIC1HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH077Q.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(16).
           05  LIMH-CURRENCY-CODE         PIC X(3).
           05  LIMH-CREATED-TS            PIC X(26).
           05  LIMH-PERIL-CODE            PIC X(4).
           05  LIMH-VOYAGE-REF            PIC X(16).
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-COUNTRY-CODE          PIC X(2).
           05  LIMH-CANCELLED-FLAG        PIC X.
           05  LIMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMH-FILLER          PIC X(30).
