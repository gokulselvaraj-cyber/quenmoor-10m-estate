      * ==================================================================
      * COPYBOOK : TARH06I5 - AMER1HULL TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARH06I5.
           05  TARH-REC-TYPE        PIC X(2).
           05  TARH-TARIFF-NO             PIC X(12).
           05  TARH-HULL-REF              PIC X(12).
           05  TARH-CANCELLED-FLAG        PIC X.
           05  TARH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARH-COUNTRY-CODE          PIC X(2).
           05  TARH-TREATY-REF            PIC X(12).
           05  TARH-VOYAGE-REF            PIC X(16).
           05  TARH-APPROVED-FLAG         PIC X.
           05  TARH-QUANTITY              PIC S9(9) COMP.
           05  TARH-FILLER          PIC X(21).
