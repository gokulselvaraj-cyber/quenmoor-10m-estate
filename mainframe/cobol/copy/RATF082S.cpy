      * ==================================================================
      * COPYBOOK : RATF082S - GULF1FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF082S.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(16).
           05  RATF-PRIORITY              PIC S9(9) COMP.
           05  RATF-LIEN-FLAG             PIC X.
           05  RATF-PERIL-CODE            PIC X(4).
           05  RATF-INSURED-NAME          PIC X(60).
           05  RATF-APPROVED-FLAG         PIC X.
           05  RATF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATF-CANCELLED-FLAG        PIC X.
           05  RATF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATF-CREATED-BY            PIC X(12).
           05  RATF-TREATY-REF            PIC X(12).
           05  RATF-FILLER          PIC X(20).
