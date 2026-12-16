      * ==================================================================
      * COPYBOOK : CARM06YW - NORDIC1MARINE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARM06YW.
           05  CARM-REC-TYPE        PIC X(2).
           05  CARM-CARRIER-NO            PIC X(12).
           05  CARM-MARINE-REF            PIC X(10).
           05  CARM-UPDATED-TS            PIC X(26).
           05  CARM-CURRENCY-CODE         PIC X(3).
           05  CARM-CONTACT-EMAIL         PIC X(80).
           05  CARM-CREATED-TS            PIC X(26).
           05  CARM-SURVEYOR-REF          PIC X(12).
           05  CARM-PERIL-CODE            PIC X(4).
           05  CARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARM-FILLER          PIC X(24).
