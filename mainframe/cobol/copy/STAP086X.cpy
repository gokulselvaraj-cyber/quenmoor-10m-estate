      * ==================================================================
      * COPYBOOK : STAP086X - GULF1PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP086X.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(10).
           05  STAP-SURVEYOR-REF          PIC X(12).
           05  STAP-UPDATED-TS            PIC X(26).
           05  STAP-PORT-OF-DISCHARGE     PIC X(5).
           05  STAP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAP-STATUS-CODE           PIC X(3).
           05  STAP-CREATED-TS            PIC X(26).
           05  STAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAP-APPROVED-FLAG         PIC X.
           05  STAP-FILLER          PIC X(25).
