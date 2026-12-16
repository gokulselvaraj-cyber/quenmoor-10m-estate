      * ==================================================================
      * COPYBOOK : CLAM05E6 - EMEA1MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM05E6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-TREATY-REF            PIC X(12).
           05  CLAM-REMARKS               PIC X(120).
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-CREATED-TS            PIC X(26).
           05  CLAM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAM-COUNTRY-CODE          PIC X(2).
           05  CLAM-FILLER          PIC X(22).
