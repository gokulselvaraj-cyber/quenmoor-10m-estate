      * ==================================================================
      * COPYBOOK : DOCH03EC - GULF HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH03EC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(10).
           05  DOCH-LIEN-FLAG             PIC X.
           05  DOCH-VOYAGE-REF            PIC X(16).
           05  DOCH-SURVEYOR-REF          PIC X(12).
           05  DOCH-UPDATED-TS            PIC X(26).
           05  DOCH-CANCELLED-FLAG        PIC X.
           05  DOCH-APPROVED-FLAG         PIC X.
           05  DOCH-QUANTITY              PIC S9(9) COMP.
           05  DOCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCH-FILLER          PIC X(28).
