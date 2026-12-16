      * ==================================================================
      * COPYBOOK : DOCP0090 - PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP0090.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(12).
           05  DOCP-UPDATED-TS            PIC X(26).
           05  DOCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCP-CREATED-BY            PIC X(12).
           05  DOCP-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-CANCELLED-FLAG        PIC X.
           05  DOCP-INSURED-NAME          PIC X(60).
           05  DOCP-REMARKS               PIC X(120).
           05  DOCP-BROKER-REF            PIC X(14).
           05  DOCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-CREATED-TS            PIC X(26).
           05  DOCP-QUANTITY              PIC S9(9) COMP.
           05  DOCP-FILLER          PIC X(28).
