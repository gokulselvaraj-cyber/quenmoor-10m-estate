      * ==================================================================
      * COPYBOOK : DOCP01D0 - APAC PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP01D0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(16).
           05  DOCP-QUANTITY              PIC S9(9) COMP.
           05  DOCP-CREATED-TS            PIC X(26).
           05  DOCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-SURVEYOR-REF          PIC X(12).
           05  DOCP-CURRENCY-CODE         PIC X(3).
           05  DOCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCP-REMARKS               PIC X(120).
           05  DOCP-FILLER          PIC X(28).
