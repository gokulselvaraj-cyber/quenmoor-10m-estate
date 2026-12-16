      * ==================================================================
      * COPYBOOK : TARH07M5 - IBERIA1HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH07M5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(16).
           05  TARH-TREATY-REF            PIC X(12).
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARH-REMARKS               PIC X(120).
           05  TARH-CREATED-BY            PIC X(12).
           05  TARH-CONTACT-EMAIL         PIC X(80).
           05  TARH-UPDATED-TS            PIC X(26).
           05  TARH-LINE-COUNT            PIC S9(9) COMP.
           05  TARH-PRIORITY              PIC S9(9) COMP.
           05  TARH-FILLER          PIC X(21).
