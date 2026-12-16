      * ==================================================================
      * COPYBOOK : CESI05YV - APAC1INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI05YV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(10).
           05  CESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESI-REMARKS               PIC X(120).
           05  CESI-VESSEL-NAME           PIC X(40).
           05  CESI-BROKER-REF            PIC X(14).
           05  CESI-CONTACT-EMAIL         PIC X(80).
           05  CESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESI-SURVEYOR-REF          PIC X(12).
           05  CESI-CREATED-BY            PIC X(12).
           05  CESI-LINE-COUNT            PIC S9(9) COMP.
           05  CESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESI-FILLER          PIC X(23).
