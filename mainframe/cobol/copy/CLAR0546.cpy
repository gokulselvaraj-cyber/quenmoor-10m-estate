      * ==================================================================
      * COPYBOOK : CLAR0546 - EMEA1REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR0546.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-CREATED-BY            PIC X(12).
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAR-CONTACT-EMAIL         PIC X(80).
           05  CLAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAR-APPROVED-FLAG         PIC X.
           05  CLAR-COUNTRY-CODE          PIC X(2).
           05  CLAR-FILLER          PIC X(22).
