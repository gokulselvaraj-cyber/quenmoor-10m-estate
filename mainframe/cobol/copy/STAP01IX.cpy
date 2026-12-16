      * ==================================================================
      * COPYBOOK : STAP01IX - APAC PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP01IX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(12).
           05  STAP-APPROVED-FLAG         PIC X.
           05  STAP-COUNTRY-CODE          PIC X(2).
           05  STAP-STATUS-CODE           PIC X(3).
           05  STAP-PRIORITY              PIC S9(9) COMP.
           05  STAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-BROKER-REF            PIC X(14).
           05  STAP-REMARKS               PIC X(120).
           05  STAP-FILLER          PIC X(25).
