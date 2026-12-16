      * ==================================================================
      * COPYBOOK : RECP01JK - APAC PROJECT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP01JK.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECOVERY-NO           PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECP-CANCELLED-FLAG        PIC X.
           05  RECP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-INSURED-NAME          PIC X(60).
           05  RECP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECP-UPDATED-TS            PIC X(26).
           05  RECP-STATUS-CODE           PIC X(3).
           05  RECP-FILLER          PIC X(24).
