      * ==================================================================
      * COPYBOOK : SURH03RG - GULF HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH03RG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(12).
           05  SURH-PORT-OF-DISCHARGE     PIC X(5).
           05  SURH-APPROVED-FLAG         PIC X.
           05  SURH-CANCELLED-FLAG        PIC X.
           05  SURH-TREATY-REF            PIC X(12).
           05  SURH-REMARKS               PIC X(120).
           05  SURH-PORT-OF-LOADING       PIC X(5).
           05  SURH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURH-FILLER          PIC X(20).
