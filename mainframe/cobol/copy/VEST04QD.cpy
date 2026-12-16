      * ==================================================================
      * COPYBOOK : VEST04QD - LEVANT TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST04QD.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(12).
           05  VEST-CANCELLED-FLAG        PIC X.
           05  VEST-COUNTRY-CODE          PIC X(2).
           05  VEST-CONTACT-EMAIL         PIC X(80).
           05  VEST-CREATED-TS            PIC X(26).
           05  VEST-UPDATED-TS            PIC X(26).
           05  VEST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VEST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VEST-PRIORITY              PIC S9(9) COMP.
           05  VEST-FILLER          PIC X(29).
