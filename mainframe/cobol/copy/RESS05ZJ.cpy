      * ==================================================================
      * COPYBOOK : RESS05ZJ - APAC1STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS05ZJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(16).
           05  RESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESS-BROKER-REF            PIC X(14).
           05  RESS-REMARKS               PIC X(120).
           05  RESS-QUANTITY              PIC S9(9) COMP.
           05  RESS-COUNTRY-CODE          PIC X(2).
           05  RESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESS-CREATED-TS            PIC X(26).
           05  RESS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-FILLER          PIC X(23).
