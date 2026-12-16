      * ==================================================================
      * COPYBOOK : COMS00H6 - STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS00H6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(16).
           05  COMS-CREATED-TS            PIC X(26).
           05  COMS-STATUS-CODE           PIC X(3).
           05  COMS-QUANTITY              PIC S9(9) COMP.
           05  COMS-VESSEL-NAME           PIC X(40).
           05  COMS-PORT-OF-LOADING       PIC X(5).
           05  COMS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMS-BROKER-REF            PIC X(14).
           05  COMS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMS-FILLER          PIC X(34).
