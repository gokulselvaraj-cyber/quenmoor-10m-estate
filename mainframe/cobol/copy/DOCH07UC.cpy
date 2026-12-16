      * ==================================================================
      * COPYBOOK : DOCH07UC - GULF1HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH07UC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(12).
           05  DOCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCH-REMARKS               PIC X(120).
           05  DOCH-PERIL-CODE            PIC X(4).
           05  DOCH-CONTACT-EMAIL         PIC X(80).
           05  DOCH-CREATED-TS            PIC X(26).
           05  DOCH-UPDATED-TS            PIC X(26).
           05  DOCH-PORT-OF-LOADING       PIC X(5).
           05  DOCH-PRIORITY              PIC S9(9) COMP.
           05  DOCH-FILLER          PIC X(28).
