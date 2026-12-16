      * ==================================================================
      * COPYBOOK : TARH03Q5 - GULF HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH03Q5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-CONTACT-EMAIL         PIC X(80).
           05  TARH-UPDATED-TS            PIC X(26).
           05  TARH-CANCELLED-FLAG        PIC X.
           05  TARH-BROKER-REF            PIC X(14).
           05  TARH-VOYAGE-REF            PIC X(16).
           05  TARH-CREATED-BY            PIC X(12).
           05  TARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARH-FILLER          PIC X(21).
