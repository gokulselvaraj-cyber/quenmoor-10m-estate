      * ==================================================================
      * COPYBOOK : REFI04AJ - BALTIC INLAND REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFI04AJ.
           05  REFI-REC-TYPE        PIC X(2).
           05  REFI-REFERRAL-NO           PIC X(12).
           05  REFI-INLAND-REF            PIC X(12).
           05  REFI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFI-LINE-COUNT            PIC S9(9) COMP.
           05  REFI-CREATED-TS            PIC X(26).
           05  REFI-PERIL-CODE            PIC X(4).
           05  REFI-VOYAGE-REF            PIC X(16).
           05  REFI-REMARKS               PIC X(120).
           05  REFI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFI-QUANTITY              PIC S9(9) COMP.
           05  REFI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFI-FILLER          PIC X(35).
