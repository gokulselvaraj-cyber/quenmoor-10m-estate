      * ==================================================================
      * COPYBOOK : ACCP06GY - AMER1PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP06GY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(16).
           05  ACCP-LIEN-FLAG             PIC X.
           05  ACCP-CREATED-TS            PIC X(26).
           05  ACCP-TREATY-REF            PIC X(12).
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCP-PRIORITY              PIC S9(9) COMP.
           05  ACCP-SURVEYOR-REF          PIC X(12).
           05  ACCP-CREATED-BY            PIC X(12).
           05  ACCP-FILLER          PIC X(26).
