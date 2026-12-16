      * ==================================================================
      * COPYBOOK : COMT07U6 - GULF1TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT07U6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(12).
           05  COMT-APPROVED-FLAG         PIC X.
           05  COMT-BROKER-REF            PIC X(14).
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMT-STATUS-CODE           PIC X(3).
           05  COMT-PORT-OF-LOADING       PIC X(5).
           05  COMT-PERIL-CODE            PIC X(4).
           05  COMT-FILLER          PIC X(22).
