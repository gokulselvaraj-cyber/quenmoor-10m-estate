      * ==================================================================
      * COPYBOOK : SETP068F - AMER1PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP068F.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(16).
           05  SETP-APPROVED-FLAG         PIC X.
           05  SETP-CREATED-TS            PIC X(26).
           05  SETP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETP-UPDATED-TS            PIC X(26).
           05  SETP-LINE-COUNT            PIC S9(9) COMP.
           05  SETP-VESSEL-NAME           PIC X(40).
           05  SETP-PORT-OF-LOADING       PIC X(5).
           05  SETP-TREATY-REF            PIC X(12).
           05  SETP-QUANTITY              PIC S9(9) COMP.
           05  SETP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETP-FILLER          PIC X(31).
