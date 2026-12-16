      * ==================================================================
      * COPYBOOK : ROUL0470 - BALTIC LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL0470.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(16).
           05  ROUL-PERIL-CODE            PIC X(4).
           05  ROUL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-UPDATED-TS            PIC X(26).
           05  ROUL-SURVEYOR-REF          PIC X(12).
           05  ROUL-PRIORITY              PIC S9(9) COMP.
           05  ROUL-APPROVED-FLAG         PIC X.
           05  ROUL-FILLER          PIC X(28).
